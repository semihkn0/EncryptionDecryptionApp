#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QStyleHints>

#include "backend/encryptedmodel.h"
#include "backend/decryptedmodel.h"
#include "backend/encryption.h"
int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    // QSettings (çıktı klasörü ayarı) bu adlarla kaydedilir
    QGuiApplication::setOrganizationName("EncryptionApp");
    QGuiApplication::setApplicationName("EncryptionApp");
    // Arayüz açık renklere göre tasarlandı; Windows koyu temadayken kontroller siyah çıkmasın.
    QGuiApplication::styleHints()->setColorScheme(Qt::ColorScheme::Light);
    QQmlApplicationEngine engine;

    qmlRegisterType<EncryptedModel>("CustomModels",1,0,"EncryptedModel");
    qmlRegisterType<DecryptedModel>("CustomModels",1,0,"DecryptedModel");
    qmlRegisterType<FileModel>("CustomModels",1,0,"FileModel");
    qmlRegisterType<Encryption>("EncryptionApp",1,0,"Encryption");

    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("EncryptionApp", "Main");



    return app.exec();
}
