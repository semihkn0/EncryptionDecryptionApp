#ifndef CRYPTOFILE_H
#define CRYPTOFILE_H

#include "blockcipher.h"

#include <QByteArray>
#include <QString>
#include <functional>

// .enc dosya formatı (tüm sayılar büyük-endian):
//
//   0   4 bayt   sihirli sözcük "ENCA"
//   4   1 bayt   sürüm (1)
//   5   1 bayt   algoritma (1 = AES-128, 2 = Blowfish-128, 3 = 3DES)
//   6   4 bayt   PBKDF2 tur sayısı
//  10  16 bayt   salt (her dosya için rastgele)
//  26   n bayt   IV (algoritmanın blok boyu kadar, rastgele)
//  ..            şifreli veri: CBC modu + PKCS#7 padding
//  son 32 bayt   HMAC-SHA256 etiketi (başlık + şifreli veri üzerinden)
//
// Anahtarlar şifreden türetilir: PBKDF2-HMAC-SHA256(şifre, salt, tur, anahtarBoyu + 32)
//   ilk anahtarBoyu bayt -> şifreleme anahtarı, son 32 bayt -> HMAC anahtarı
// Çözerken önce etiket doğrulanır; tutmazsa (yanlış şifre ya da değiştirilmiş dosya)
// tek bayt bile çözülmez.

namespace CryptoFile {

constexpr int kDefaultIterations = 200000;
constexpr int kMinPasswordLength = 8;

// İlerleme: 0.0 - 1.0
using ProgressFn = std::function<void(double)>;

// RFC 8018 PBKDF2, PRF = HMAC-SHA256
QByteArray pbkdf2Sha256(const QByteArray &password, const QByteArray &salt, int iterations, int length);

// Başarısızsa false döner ve *error doldurulur; çıktı dosyası hiç oluşmaz.
bool encryptFile(const QString &inputPath, const QString &outputPath, Algorithm alg,
                 const QString &password, const ProgressFn &progress, QString *error,
                 int iterations = kDefaultIterations);

// Yalnızca başlığı okur: dosya bizim formatımızdaysa algoritmasını verir.
bool readAlgorithm(const QString &path, Algorithm *alg);

// Algoritma dosya başlığından okunur ve *algOut'a yazılır.
bool decryptFile(const QString &inputPath, const QString &outputPath, const QString &password,
                 Algorithm *algOut, const ProgressFn &progress, QString *error);

} // namespace CryptoFile

#endif // CRYPTOFILE_H
