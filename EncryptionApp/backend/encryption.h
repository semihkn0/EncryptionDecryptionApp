#ifndef ENCRYPTION_H
#define ENCRYPTION_H

#include <QObject>
#include "AES.hpp"
#include "blowfish.h"

class Encryption : public QObject
{
    Q_OBJECT
public:
    explicit Encryption(QObject *parent = nullptr);

    Q_INVOKABLE QString encryptAes(const QString &input, const QString &key);
    Q_INVOKABLE QString decryptAes(const QString &input, const QString &key);

    Q_INVOKABLE QString encryptBlowfish(const QString &input, const QString &key);
    Q_INVOKABLE QString decryptBlowfish(const QString &input, const QString &key);

    //Q_INVOKABLE QString encrypt3Des(const QString &input, const QString &key);
    //Q_INVOKABLE QString decrypt3Des(const QString &input, const QString &key);


    Q_INVOKABLE void processFile(const QString &filePath, const QString &key, const QString &type, const QString &status);

signals:
    void fileProcessed(const QString &outputPath, const QString &status, const QString &type, const QString &key);
    void processCompleted(bool success);

private:
    Cipher::Aes<128> *aes;
};

#endif // ENCRYPTION_H
