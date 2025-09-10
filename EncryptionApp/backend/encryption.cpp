#include "encryption.h"
#include <QFile>
#include <QTextStream>
#include <QDir>
#include <QFileInfo>
#include <QDebug>
#include <QStandardPaths>
#include <QCoreApplication>

Encryption::Encryption(QObject *parent)
    : QObject{parent}
{}

QString Encryption::encryptAes(const QString &input, const QString &key)
{
    QByteArray data= input.toUtf8();
    QByteArray keyData= key.toUtf8();

    if(keyData.size()!= 16){
        return "Error: Key must be 16 bytes";
    }

    int paddingLength = 16- (data.size()%16);
    data.append(QByteArray(paddingLength, static_cast<char>(paddingLength)));

    aes= new Cipher::Aes<128>(reinterpret_cast<unsigned char*>(keyData.data()));

    QByteArray encryptedData;
    for(int i =0;i<data.size();i+=16){
        unsigned char block[16];
        std::memcpy(block, data.constData()+i, 16);
        aes->encrypt_block(block);
        encryptedData.append(reinterpret_cast<char*>(block), 16);
    }

    delete aes;
    aes=nullptr;

    return QString(encryptedData.toHex());
}

QString Encryption::decryptAes(const QString &input, const QString &key)
{
    QByteArray data= QByteArray::fromHex(input.toUtf8());
    QByteArray keyData= key.toUtf8();

    if(keyData.size()!= 16){
        return "Error: Key must be 16 bytes";
    }
    if(data.size() % 16 != 0){
        return "Error: Input data must be a multiple of 16 bytes";
    }

    aes= new Cipher::Aes<128>(reinterpret_cast<unsigned char*>(keyData.data()));

    QByteArray decryptedData;
    for(int i =0;i<data.size();i+=16){
        unsigned char block[16];
        std::memcpy(block, data.constData()+i, 16);
        aes->decrypt_block(block);
        decryptedData.append(reinterpret_cast<char*>(block), 16);
    }

    delete aes;
    aes=nullptr;

    if(!decryptedData.isEmpty()){
        int paddingLength= decryptedData.back();
        if(paddingLength>0 &&paddingLength<=16){
            decryptedData.chop(paddingLength);
        }
    }

    return QString(decryptedData);
}

QString Encryption::encryptBlowfish(const QString &input, const QString &key){
    QByteArray data = input.toUtf8();
    QByteArray keyData = key.toUtf8();

    if (keyData.size() < 4 || keyData.size() > 56)
        return "Error: Key must be 4–56 bytes";

    // PKCS#5/7 padding for 8-byte blocks
    int paddingLength = 8 - (data.size() % 8);
    data.append(QByteArray(paddingLength, static_cast<char>(paddingLength)));

    Blowfish bf(reinterpret_cast<const unsigned char*>(keyData.constData()), keyData.size());

    QByteArray encryptedData;
    for (int i = 0; i < data.size(); i += 8) {
        uint32_t left, right;
        memcpy(&left, data.constData() + i, 4);
        memcpy(&right, data.constData() + i + 4, 4);
        bf.EncryptBlock(&left, &right);
        encryptedData.append(reinterpret_cast<const char*>(&left), 4);
        encryptedData.append(reinterpret_cast<const char*>(&right), 4);
    }

    return QString(encryptedData.toHex());
}


QString Encryption::decryptBlowfish(const QString &input, const QString &key){
    QByteArray data = QByteArray::fromHex(input.toUtf8());
    QByteArray keyData = key.toUtf8();

    if (keyData.size() < 4 || keyData.size() > 56)
        return "Error: Key must be 4–56 bytes";
    if (data.size() % 8 != 0)
        return "Error: Input must be multiple of 8 bytes";

    Blowfish bf(reinterpret_cast<const unsigned char*>(keyData.constData()), keyData.size());

    QByteArray decryptedData;
    for (int i = 0; i < data.size(); i += 8) {
        uint32_t left, right;
        memcpy(&left, data.constData() + i, 4);
        memcpy(&right, data.constData() + i + 4, 4);
        bf.DecryptBlock(&left, &right);
        decryptedData.append(reinterpret_cast<const char*>(&left), 4);
        decryptedData.append(reinterpret_cast<const char*>(&right), 4);
    }

    // Remove padding
    if (!decryptedData.isEmpty()) {
        int pad = static_cast<unsigned char>(decryptedData.back());
        if (pad > 0 && pad <= 8)
            decryptedData.chop(pad);
    }

    return QString::fromUtf8(decryptedData);
}

/*
QString Encryption::encrypt3Des(const QString &input, const QString &key){

}

QString Encryption::decrypt3Des(const QString &input, const QString &key){

}

*/

void Encryption::processFile(const QString &filePath, const QString &key, const QString &type, const QString &status)
{
    QFile inFile(filePath);
    if (!inFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning("Input file not opened");
        return;
    }

    QTextStream in(&inFile);
    QString input = in.readAll();
    inFile.close();


    QString result;
    if (status == "Encrypt") {
        if(type=="Aes"){
            result = decryptAes(input, key);
        }
        else if(type=="Blowfish"){
            result = decryptBlowfish(input, key);
        }
        else if(type=="3 Des"){
            //result = decrypt3Des(input, key);
        }
    }
    else if (status == "Decrypt") {
        if(type=="Aes"){
            result = encryptAes(input, key);
        }
        else if(type=="Blowfish"){
            result = encryptBlowfish(input, key);
        }
        else if(type=="3 Des"){
            //result = decrypt3Des(input, key);
        }
    }


    // Çıkış klasörü belirleme
    QString baseDir = QCoreApplication::applicationDirPath();
    QDir dir(baseDir);
    dir.cdUp();
    dir.cdUp();

    QString outDir;
    if (status == "Decrypt") {
        outDir = dir.absolutePath() + "/OutputEncrypted";
    } else {
        outDir = dir.absolutePath() + "/OutputDecrypted";
    }
    QDir().mkpath(outDir);


    QString fileName = QFileInfo(filePath).fileName();

    if (status == "Decrypt") {
        fileName.replace("Decrypted", "");
        fileName = "Encrypted" + fileName;
    } else {
        fileName.replace("Encrypted", "");
        fileName = "Decrypted" + fileName;
    }

    QString outputPath = outDir + "/" + fileName;

    QFile outFile(outputPath);
    if (!outFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning("Output file not opened");
        return;
    }

    QTextStream out(&outFile);
    out << result;
    outFile.close();

    emit fileProcessed(outputPath, status, type, key);
    emit processCompleted(true);
    return;
}

