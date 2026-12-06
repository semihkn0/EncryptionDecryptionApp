#ifndef ENCRYPTION_H
#define ENCRYPTION_H

#include <QFutureWatcher>
#include <QObject>
#include <QString>
#include <QUrl>

// QML ile şifreleme çekirdeği (cryptofile) arasındaki köprü.
// Asıl iş arka plan thread'inde yapılır; arayüz donmaz, ilerleme "progress" ile izlenir.
class Encryption : public QObject
{
    Q_OBJECT
    // Kullanıcının seçtiği çıktı klasörü. Boşsa çıktı, işlenen dosyanın yanına yazılır.
    // Seçim QSettings ile saklanır; uygulama yeniden açılınca hatırlanır.
    Q_PROPERTY(QString outputFolder READ outputFolder NOTIFY outputFolderChanged)
    Q_PROPERTY(bool busy READ busy NOTIFY busyChanged)
    Q_PROPERTY(double progress READ progress NOTIFY progressChanged)     // 0.0 - 1.0
    Q_PROPERTY(QString busyText READ busyText NOTIFY busyChanged)        // "Encrypting rapor.pdf"
    Q_PROPERTY(int minPasswordLength READ minPasswordLength CONSTANT)

public:
    struct Result {
        bool ok = false;
        QString message;
        QString outputPath;
        QString algorithm;
    };

    explicit Encryption(QObject *parent = nullptr);
    ~Encryption() override;

    QString outputFolder() const { return m_outputFolder; }
    bool busy() const { return m_busy; }
    double progress() const { return m_progress; }
    QString busyText() const { return m_busyText; }
    int minPasswordLength() const;

    // status: kullanıcının baktığı liste. "Decrypt" listesindeki (düz) dosyalar şifrelenir,
    // "Encrypt" listesindeki (.enc) dosyalar çözülür. Çözerken algoritma dosya başlığından okunur.
    // Şifreleme: rapor.pdf -> rapor.pdf.enc   Çözme: rapor.pdf.enc -> rapor.pdf
    Q_INVOKABLE void processFile(const QString &filePath, const QString &password,
                                 const QString &type, const QString &status);

    // .enc dosyasının başlığından algoritma adı ("Aes" / "Blowfish" / "3DES"); bizim dosyamız değilse "".
    Q_INVOKABLE QString algorithmOf(const QString &filePath) const;

    Q_INVOKABLE void setOutputFolder(const QUrl &folderUrl);
    Q_INVOKABLE void clearOutputFolder();

public slots:
    void openFolder();

signals:
    void fileProcessed(const QString &outputPath, const QString &status, const QString &type, const QString &key);
    void processCompleted(bool success, const QString &message);
    void outputFolderChanged();
    void busyChanged();
    void progressChanged();

private:
    void onFinished();
    void setBusy(bool busy, const QString &text = QString());
    QString outputDirFor(const QString &inputPath) const;

    QFutureWatcher<Result> m_watcher;
    QString m_outputFolder;
    QString m_lastOutputDir;
    bool m_busy = false;
    double m_progress = 0.0;
    QString m_busyText;

    // İş bitince fileProcessed'e geçilecek bilgiler
    QString m_pendingStatus;
    QString m_pendingKey;
};

#endif // ENCRYPTION_H
