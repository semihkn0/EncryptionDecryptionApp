#include "encryption.h"
#include "cryptofile.h"

#include <QDesktopServices>
#include <QDir>
#include <QFileInfo>
#include <QPromise>
#include <QSettings>
#include <QStandardPaths>
#include <QtConcurrent/QtConcurrentRun>

namespace {

const QString kEncExtension = QStringLiteral(".enc");
const QString kOutputFolderKey = QStringLiteral("outputFolder");
constexpr int kProgressSteps = 1000;

// Var olan dosyanın üzerine yazma: "rapor (1).pdf", "rapor (2).pdf" ...
QString uniquePath(const QString &path)
{
    if (!QFileInfo::exists(path))
        return path;
    const QFileInfo info(path);
    const QString base = info.path() + '/' + info.completeBaseName();
    const QString suffix = info.suffix().isEmpty() ? QString() : '.' + info.suffix();
    for (int i = 1;; ++i) {
        const QString candidate = QStringLiteral("%1 (%2)%3").arg(base).arg(i).arg(suffix);
        if (!QFileInfo::exists(candidate))
            return candidate;
    }
}

// rapor.pdf -> rapor.pdf.enc  /  rapor.pdf.enc -> rapor.pdf
QString outputFileName(const QString &inputName, bool encrypting)
{
    if (encrypting)
        return inputName + kEncExtension;
    if (inputName.endsWith(kEncExtension, Qt::CaseInsensitive))
        return inputName.chopped(kEncExtension.size());
    return inputName + QStringLiteral(".dec");
}

// Arka plan thread'inde çalışır. QObject'lere dokunmaz; ilerlemeyi QPromise ile bildirir.
void runJob(QPromise<Encryption::Result> &promise, QString inputPath, QString outDir, bool encrypting,
            Algorithm alg, QString password)
{
    promise.setProgressRange(0, kProgressSteps);
    const auto progress = [&promise](double v) { promise.setProgressValue(int(v * kProgressSteps)); };

    Encryption::Result r;
    const QString outputPath =
        uniquePath(outDir + '/' + outputFileName(QFileInfo(inputPath).fileName(), encrypting));
    QString error;
    if (encrypting)
        r.ok = CryptoFile::encryptFile(inputPath, outputPath, alg, password, progress, &error);
    else
        r.ok = CryptoFile::decryptFile(inputPath, outputPath, password, &alg, progress, &error);

    r.algorithm = algorithmName(alg);
    if (r.ok) {
        r.outputPath = outputPath;
        r.message = "Saved: " + QDir::toNativeSeparators(outputPath);
    } else {
        r.message = error;
    }
    promise.addResult(r);
}

} // namespace

Encryption::Encryption(QObject *parent)
    : QObject{parent}
{
    const QString saved = QSettings().value(kOutputFolderKey).toString();
    if (!saved.isEmpty() && QFileInfo(saved).isDir())
        m_outputFolder = saved;

    // QFutureWatcher sinyalleri ana thread'de gelir; arayüzü güncellemek güvenli.
    connect(&m_watcher, &QFutureWatcher<Result>::progressValueChanged, this, [this](int value) {
        m_progress = double(value) / kProgressSteps;
        emit progressChanged();
    });
    connect(&m_watcher, &QFutureWatcher<Result>::finished, this, &Encryption::onFinished);
}

Encryption::~Encryption()
{
    // Uygulama kapanırken iş sürüyorsa bitmesini bekle (thread yarıda bırakılmaz)
    m_watcher.waitForFinished();
}

int Encryption::minPasswordLength() const
{
    return CryptoFile::kMinPasswordLength;
}

void Encryption::processFile(const QString &filePath, const QString &password, const QString &type, const QString &status)
{
    if (m_busy) {
        emit processCompleted(false, "Please wait until the current file is finished");
        return;
    }
    if (password.size() < CryptoFile::kMinPasswordLength) {
        emit processCompleted(false, QStringLiteral("Password must be at least %1 characters")
                                         .arg(CryptoFile::kMinPasswordLength));
        return;
    }

    // QML'den "file:///C:/.../Masa%C3%BCst%C3%BC/not.txt" gibi URL gelebilir;
    // toLocalFile() yüzde kodlamasını çözer (elle "file:///" silmek boşluklu/Türkçe yolları bozar).
    const QString localPath = filePath.startsWith("file:") ? QUrl(filePath).toLocalFile() : filePath;
    if (!QFileInfo(localPath).isFile()) {
        emit processCompleted(false, "File not found: " + QDir::toNativeSeparators(localPath));
        return;
    }

    const bool encrypting = (status == "Decrypt");
    Algorithm alg = Algorithm::Aes; // çözerken dosya başlığından okunur
    if (encrypting && !algorithmFromName(type, &alg)) {
        emit processCompleted(false, "Unknown algorithm: " + type);
        return;
    }

    const QString outDir = outputDirFor(localPath);
    if (!QDir().mkpath(outDir)) {
        emit processCompleted(false, "Output folder could not be created");
        return;
    }

    m_pendingStatus = status;
    m_pendingKey = password;
    m_lastOutputDir = outDir;
    setBusy(true, (encrypting ? "Encrypting " : "Decrypting ") + QFileInfo(localPath).fileName());

    m_watcher.setFuture(QtConcurrent::run(runJob, localPath, outDir, encrypting, alg, password));
}

void Encryption::onFinished()
{
    const QFuture<Result> future = m_watcher.future();
    const Result r = future.resultCount() > 0 ? future.result() : Result{};
    const QString status = m_pendingStatus;
    const QString key = m_pendingKey;
    m_pendingKey.clear();
    setBusy(false);

    if (r.ok)
        emit fileProcessed(r.outputPath, status, r.algorithm, key);
    emit processCompleted(r.ok, r.message.isEmpty() ? QStringLiteral("Unknown error") : r.message);
}

void Encryption::setBusy(bool busy, const QString &text)
{
    m_busy = busy;
    m_busyText = text;
    m_progress = 0.0;
    emit progressChanged();
    emit busyChanged();
}

// Çıktı klasörü: kullanıcı seçtiyse o, seçmediyse işlenen dosyanın klasörü.
QString Encryption::outputDirFor(const QString &inputPath) const
{
    if (!m_outputFolder.isEmpty())
        return m_outputFolder;
    return QFileInfo(inputPath).absolutePath();
}

QString Encryption::algorithmOf(const QString &filePath) const
{
    const QString localPath = filePath.startsWith("file:") ? QUrl(filePath).toLocalFile() : filePath;
    Algorithm alg;
    return CryptoFile::readAlgorithm(localPath, &alg) ? algorithmName(alg) : QString();
}

void Encryption::setOutputFolder(const QUrl &folderUrl)
{
    const QString folder = folderUrl.toLocalFile();
    if (folder.isEmpty() || folder == m_outputFolder)
        return;
    m_outputFolder = folder;
    QSettings().setValue(kOutputFolderKey, folder);
    emit outputFolderChanged();
}

void Encryption::clearOutputFolder()
{
    if (m_outputFolder.isEmpty())
        return;
    m_outputFolder.clear();
    QSettings().remove(kOutputFolderKey);
    emit outputFolderChanged();
}

// Seçili çıktı klasörünü, yoksa son işlemin klasörünü, o da yoksa Belgeler'i açar.
void Encryption::openFolder()
{
    QString dir = m_outputFolder;
    if (dir.isEmpty())
        dir = m_lastOutputDir;
    if (dir.isEmpty())
        dir = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    QDesktopServices::openUrl(QUrl::fromLocalFile(dir));
}
