#ifndef BLOCKCIPHER_H
#define BLOCKCIPHER_H

#include <QByteArray>
#include <QString>
#include <memory>

// Üç algoritma için ortak arayüz. CBC modu yalnızca bu arayüzü bilir;
// böylece CBC bir kez yazılır, AES / Blowfish / 3DES hepsi onu kullanır.
class BlockCipher
{
public:
    virtual ~BlockCipher() = default;
    virtual int blockSize() const = 0;                     // bayt
    virtual void encryptBlock(unsigned char *block) = 0;   // yerinde
    virtual void decryptBlock(unsigned char *block) = 0;   // yerinde
};

// Dosya başlığına yazılan algoritma numaraları. Değerleri değiştirmek eski dosyaları bozar.
enum class Algorithm : unsigned char {
    Aes = 1,
    Blowfish = 2,
    TripleDes = 3,
};

// "Aes" / "Blowfish" / "3DES"  <->  Algorithm
bool algorithmFromName(const QString &name, Algorithm *out);
QString algorithmName(Algorithm alg);

int algorithmKeySize(Algorithm alg);   // AES-128: 16, Blowfish: 16, 3DES: 24
int algorithmBlockSize(Algorithm alg); // AES: 16, Blowfish ve 3DES: 8

// key.size() == algorithmKeySize(alg) olmalı
std::unique_ptr<BlockCipher> makeCipher(Algorithm alg, const QByteArray &key);

#endif // BLOCKCIPHER_H
