#include "blockcipher.h"
#include "AES.hpp"
#include "blowfish.h"
#include "des.h"

#include <cstring>

namespace {

class AesCipher : public BlockCipher
{
public:
    explicit AesCipher(const QByteArray &key)
        : m_key(key)
        , m_aes(reinterpret_cast<unsigned char *>(m_key.data()))
    {
    }
    int blockSize() const override { return 16; }
    void encryptBlock(unsigned char *block) override { m_aes.encrypt_block(block); }
    void decryptBlock(unsigned char *block) override { m_aes.decrypt_block(block); }

private:
    QByteArray m_key; // AES.hpp yapıcısı const olmayan işaretçi istiyor
    Cipher::Aes<128> m_aes;
};

// Blowfish bloğu iki 32 bitlik yarım olarak işler. Baytlar büyük-endian okunur;
// bu, standart Blowfish (ve OpenSSL'in bf-cbc'si) ile aynı bayt düzenidir.
uint32_t loadBe32(const unsigned char *p)
{
    return (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) | (uint32_t(p[2]) << 8) | uint32_t(p[3]);
}

void storeBe32(uint32_t v, unsigned char *p)
{
    p[0] = static_cast<unsigned char>(v >> 24);
    p[1] = static_cast<unsigned char>(v >> 16);
    p[2] = static_cast<unsigned char>(v >> 8);
    p[3] = static_cast<unsigned char>(v);
}

class BlowfishCipher : public BlockCipher
{
public:
    explicit BlowfishCipher(const QByteArray &key)
        : m_bf(reinterpret_cast<const unsigned char *>(key.constData()), key.size())
    {
    }
    int blockSize() const override { return 8; }
    void encryptBlock(unsigned char *block) override
    {
        uint32_t l = loadBe32(block), r = loadBe32(block + 4);
        m_bf.EncryptBlock(&l, &r);
        storeBe32(l, block);
        storeBe32(r, block + 4);
    }
    void decryptBlock(unsigned char *block) override
    {
        uint32_t l = loadBe32(block), r = loadBe32(block + 4);
        m_bf.DecryptBlock(&l, &r);
        storeBe32(l, block);
        storeBe32(r, block + 4);
    }

private:
    Blowfish m_bf;
};

class TripleDesCipher : public BlockCipher
{
public:
    explicit TripleDesCipher(const QByteArray &key)
        : m_des(reinterpret_cast<const unsigned char *>(key.constData()))
    {
    }
    int blockSize() const override { return 8; }
    void encryptBlock(unsigned char *block) override { m_des.EncryptBlock(block); }
    void decryptBlock(unsigned char *block) override { m_des.DecryptBlock(block); }

private:
    TripleDes m_des;
};

} // namespace

bool algorithmFromName(const QString &name, Algorithm *out)
{
    if (name == QLatin1String("Aes"))
        *out = Algorithm::Aes;
    else if (name == QLatin1String("Blowfish"))
        *out = Algorithm::Blowfish;
    else if (name == QLatin1String("3DES"))
        *out = Algorithm::TripleDes;
    else
        return false;
    return true;
}

QString algorithmName(Algorithm alg)
{
    switch (alg) {
    case Algorithm::Aes: return QStringLiteral("Aes");
    case Algorithm::Blowfish: return QStringLiteral("Blowfish");
    case Algorithm::TripleDes: return QStringLiteral("3DES");
    }
    return QString();
}

int algorithmKeySize(Algorithm alg)
{
    switch (alg) {
    case Algorithm::Aes: return 16;
    case Algorithm::Blowfish: return 16;
    case Algorithm::TripleDes: return 24;
    }
    return 0;
}

int algorithmBlockSize(Algorithm alg)
{
    return alg == Algorithm::Aes ? 16 : 8;
}

std::unique_ptr<BlockCipher> makeCipher(Algorithm alg, const QByteArray &key)
{
    if (key.size() != algorithmKeySize(alg))
        return nullptr;
    switch (alg) {
    case Algorithm::Aes: return std::make_unique<AesCipher>(key);
    case Algorithm::Blowfish: return std::make_unique<BlowfishCipher>(key);
    case Algorithm::TripleDes: return std::make_unique<TripleDesCipher>(key);
    }
    return nullptr;
}
