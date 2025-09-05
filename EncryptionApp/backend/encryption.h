#ifndef ENCRYPTION_H
#define ENCRYPTION_H

#include <QObject>
#include "AES.hpp"

class Encryption : public QObject
{
    Q_OBJECT
public:
    explicit Encryption(QObject *parent = nullptr);
    Q_INVOKABLE QString encrypt(const QString &input, const QString &key);
    Q_INVOKABLE QString decrypt(const QString &input, const QString &key);

    Q_INVOKABLE void processFile(const QString &filePath, const QString &key, const QString &status);

private:
    Cipher::Aes<128> *aes;
};

#endif // ENCRYPTION_H
