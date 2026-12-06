#include "cryptofile.h"

#include <QFile>
#include <QMessageAuthenticationCode>
#include <QRandomGenerator>
#include <QSaveFile>
#include <cstring>

namespace CryptoFile {

namespace {

const QByteArray kMagic("ENCA");
constexpr unsigned char kVersion = 1;
constexpr int kSaltSize = 16;
constexpr int kTagSize = 32;          // HMAC-SHA256
constexpr int kFixedHeader = 4 + 1 + 1 + 4 + kSaltSize;
constexpr qint64 kChunk = 1 << 20;    // dosya 1 MB'lık parçalarla işlenir
constexpr int kMaxIterations = 10000000;

const QString kWrongPassword = QStringLiteral("Wrong password or the file was modified");

QByteArray randomBytes(int n)
{
    const int words = (n + 3) / 4;
    QByteArray b(words * 4, Qt::Uninitialized);
    // system(): işletim sisteminin kriptografik rastgele sayı kaynağı
    QRandomGenerator::system()->fillRange(reinterpret_cast<quint32 *>(b.data()), words);
    b.truncate(n);
    return b;
}

void appendBe32(QByteArray &out, quint32 v)
{
    out.append(char(v >> 24)).append(char(v >> 16)).append(char(v >> 8)).append(char(v));
}

quint32 readBe32(const char *p)
{
    const auto *u = reinterpret_cast<const unsigned char *>(p);
    return (quint32(u[0]) << 24) | (quint32(u[1]) << 16) | (quint32(u[2]) << 8) | quint32(u[3]);
}

// Etiketleri karşılaştırırken ilk farklı baytta durmamak için (zamanlama saldırısı)
bool constantTimeEqual(const QByteArray &a, const QByteArray &b)
{
    if (a.size() != b.size())
        return false;
    unsigned char diff = 0;
    for (int i = 0; i < a.size(); ++i)
        diff |= static_cast<unsigned char>(a[i] ^ b[i]);
    return diff == 0;
}

// CBC: her düz blok, şifrelemeden önce bir önceki şifreli blokla XOR'lanır.
// İlk blok IV ile XOR'lanır. Böylece aynı düz bloklar farklı şifreli bloklara dönüşür (ECB'nin aksine).
void cbcEncrypt(BlockCipher &cipher, QByteArray &chain, char *data, qint64 size)
{
    const int bs = cipher.blockSize();
    auto *p = reinterpret_cast<unsigned char *>(data);
    auto *prev = reinterpret_cast<unsigned char *>(chain.data());
    for (qint64 i = 0; i < size; i += bs) {
        for (int j = 0; j < bs; ++j)
            p[i + j] ^= prev[j];
        cipher.encryptBlock(p + i);
        std::memcpy(prev, p + i, bs);
    }
}

void cbcDecrypt(BlockCipher &cipher, QByteArray &chain, char *data, qint64 size)
{
    const int bs = cipher.blockSize();
    auto *p = reinterpret_cast<unsigned char *>(data);
    auto *prev = reinterpret_cast<unsigned char *>(chain.data());
    unsigned char saved[16];
    for (qint64 i = 0; i < size; i += bs) {
        std::memcpy(saved, p + i, bs);   // şifreli bloğu sakla: bir sonraki bloğun "öncesi" olacak
        cipher.decryptBlock(p + i);
        for (int j = 0; j < bs; ++j)
            p[i + j] ^= prev[j];
        std::memcpy(prev, saved, bs);
    }
}

void report(const ProgressFn &progress, double value)
{
    if (progress)
        progress(value);
}

bool fail(QString *error, const QString &message)
{
    if (error)
        *error = message;
    return false;
}

} // namespace

QByteArray pbkdf2Sha256(const QByteArray &password, const QByteArray &salt, int iterations, int length)
{
    QMessageAuthenticationCode mac(QCryptographicHash::Sha256, password);
    QByteArray derived;
    for (quint32 blockIndex = 1; derived.size() < length; ++blockIndex) {
        // U1 = HMAC(şifre, salt || blok numarası)
        QByteArray counter;
        appendBe32(counter, blockIndex);
        mac.reset();
        mac.addData(salt);
        mac.addData(counter);
        QByteArray u = mac.result();
        QByteArray t = u;
        // Ui = HMAC(şifre, U(i-1)),  T = U1 ^ U2 ^ ... ^ Uc
        for (int i = 1; i < iterations; ++i) {
            mac.reset();
            mac.addData(u);
            u = mac.result();
            for (int j = 0; j < t.size(); ++j)
                t[j] = static_cast<char>(t[j] ^ u[j]);
        }
        derived += t;
    }
    return derived.left(length);
}

bool readAlgorithm(const QString &path, Algorithm *alg)
{
    QFile in(path);
    if (!in.open(QIODevice::ReadOnly))
        return false;
    const QByteArray head = in.read(6);
    if (head.size() != 6 || !head.startsWith(kMagic) || static_cast<unsigned char>(head[4]) != kVersion)
        return false;
    const auto a = static_cast<Algorithm>(static_cast<unsigned char>(head[5]));
    if (algorithmName(a).isEmpty())
        return false;
    *alg = a;
    return true;
}

bool encryptFile(const QString &inputPath, const QString &outputPath, Algorithm alg,
                 const QString &password, const ProgressFn &progress, QString *error, int iterations)
{
    QFile in(inputPath);
    if (!in.open(QIODevice::ReadOnly))
        return fail(error, QStringLiteral("Input file could not be opened"));

    const int keySize = algorithmKeySize(alg);
    const int bs = algorithmBlockSize(alg);
    const QByteArray salt = randomBytes(kSaltSize);
    QByteArray iv = randomBytes(bs);

    const QByteArray keys = pbkdf2Sha256(password.toUtf8(), salt, iterations, keySize + kTagSize);
    auto cipher = makeCipher(alg, keys.left(keySize));
    QMessageAuthenticationCode mac(QCryptographicHash::Sha256, keys.mid(keySize));

    QByteArray header = kMagic;
    header.append(char(kVersion)).append(char(alg));
    appendBe32(header, quint32(iterations));
    header += salt;
    header += iv;

    // QSaveFile önce geçici dosyaya yazar, commit() ile yerine koyar:
    // yarıda kalan işlemde yarım/bozuk .enc dosyası kalmaz.
    QSaveFile out(outputPath);
    if (!out.open(QIODevice::WriteOnly))
        return fail(error, QStringLiteral("Output file could not be written"));
    out.write(header);
    mac.addData(header);

    const qint64 total = in.size();
    qint64 done = 0;
    QByteArray carry; // blok boyuna tamamlanmamış artık baytlar
    while (true) {
        QByteArray chunk = carry + in.read(kChunk);
        const bool last = in.atEnd();
        if (last) {
            // PKCS#7: N bayt eksikse N adet N değerli bayt (tam blokta bir blok daha)
            const int pad = bs - int(chunk.size() % bs);
            chunk.append(QByteArray(pad, char(pad)));
            carry.clear();
        } else {
            const qint64 whole = chunk.size() - chunk.size() % bs;
            carry = chunk.mid(whole);
            chunk.truncate(whole);
        }
        cbcEncrypt(*cipher, iv, chunk.data(), chunk.size());
        mac.addData(chunk);
        if (out.write(chunk) != chunk.size())
            return fail(error, QStringLiteral("Output file could not be written"));

        done = in.pos();
        report(progress, total > 0 ? double(done) / double(total) : 1.0);
        if (last)
            break;
    }

    out.write(mac.result());
    if (!out.commit())
        return fail(error, QStringLiteral("Output file could not be written"));
    return true;
}

bool decryptFile(const QString &inputPath, const QString &outputPath, const QString &password,
                 Algorithm *algOut, const ProgressFn &progress, QString *error)
{
    const QString notOurs = QStringLiteral("This is not an EncryptionApp file");

    QFile in(inputPath);
    if (!in.open(QIODevice::ReadOnly))
        return fail(error, QStringLiteral("Input file could not be opened"));

    // --- Başlığı oku ---
    const QByteArray fixed = in.read(kFixedHeader);
    if (fixed.size() != kFixedHeader || !fixed.startsWith(kMagic))
        return fail(error, notOurs);
    if (static_cast<unsigned char>(fixed[4]) != kVersion)
        return fail(error, QStringLiteral("Unsupported file version"));

    const auto alg = static_cast<Algorithm>(static_cast<unsigned char>(fixed[5]));
    if (algorithmName(alg).isEmpty())
        return fail(error, notOurs);
    const quint32 iterations = readBe32(fixed.constData() + 6);
    if (iterations < 1 || iterations > kMaxIterations)
        return fail(error, notOurs);
    const QByteArray salt = fixed.mid(10, kSaltSize);

    const int keySize = algorithmKeySize(alg);
    const int bs = algorithmBlockSize(alg);
    QByteArray iv = in.read(bs);
    const qint64 headerSize = kFixedHeader + bs;
    const qint64 cipherSize = in.size() - headerSize - kTagSize;
    if (iv.size() != bs || cipherSize < bs || cipherSize % bs != 0)
        return fail(error, notOurs);
    if (algOut)
        *algOut = alg;

    const QByteArray keys = pbkdf2Sha256(password.toUtf8(), salt, int(iterations), keySize + kTagSize);
    auto cipher = makeCipher(alg, keys.left(keySize));

    // --- 1. geçiş: HMAC etiketini doğrula (ilerlemenin ilk yarısı) ---
    QMessageAuthenticationCode mac(QCryptographicHash::Sha256, keys.mid(keySize));
    in.seek(0);
    qint64 remaining = headerSize + cipherSize;
    while (remaining > 0) {
        const QByteArray chunk = in.read(qMin(kChunk, remaining));
        if (chunk.isEmpty())
            return fail(error, QStringLiteral("Input file could not be read"));
        mac.addData(chunk);
        remaining -= chunk.size();
        report(progress, 0.5 * double(headerSize + cipherSize - remaining) / double(headerSize + cipherSize));
    }
    if (!constantTimeEqual(mac.result(), in.read(kTagSize)))
        return fail(error, kWrongPassword);

    // --- 2. geçiş: çöz ve yaz ---
    QSaveFile out(outputPath);
    if (!out.open(QIODevice::WriteOnly))
        return fail(error, QStringLiteral("Output file could not be written"));

    in.seek(headerSize);
    remaining = cipherSize;
    while (remaining > 0) {
        QByteArray chunk = in.read(qMin(kChunk, remaining));   // kChunk blok boyunun katı
        if (chunk.isEmpty() || chunk.size() % bs != 0)
            return fail(error, QStringLiteral("Input file could not be read"));
        remaining -= chunk.size();
        cbcDecrypt(*cipher, iv, chunk.data(), chunk.size());

        if (remaining == 0) {
            // Son parça: PKCS#7 padding'i doğrula ve at.
            // Etiket doğru olduğu için buraya bozuk veri gelmez; yine de kontrol edilir.
            const int pad = static_cast<unsigned char>(chunk.back());
            if (pad < 1 || pad > bs || pad > chunk.size())
                return fail(error, kWrongPassword);
            for (int i = chunk.size() - pad; i < chunk.size(); ++i)
                if (static_cast<unsigned char>(chunk[i]) != pad)
                    return fail(error, kWrongPassword);
            chunk.chop(pad);
        }
        if (out.write(chunk) != chunk.size())
            return fail(error, QStringLiteral("Output file could not be written"));
        report(progress, 0.5 + 0.5 * double(cipherSize - remaining) / double(cipherSize));
    }

    if (!out.commit())
        return fail(error, QStringLiteral("Output file could not be written"));
    return true;
}

} // namespace CryptoFile
