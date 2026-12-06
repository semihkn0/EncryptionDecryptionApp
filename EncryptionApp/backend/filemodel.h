#ifndef FILEMODEL_H
#define FILEMODEL_H

#include <QAbstractListModel>
#include <QObject>
#include "fileitem.h"

class FileModel : public QAbstractListModel
{
    Q_OBJECT
public:
    enum Roles{
        FilePathRole = Qt::UserRole,
        FileNameRole,
        FileStatusRole,
        FileEncTypeRole,
        FileEncKeyRole
    };


    // storageKey boş değilse liste QSettings'e kaydedilir ve açılışta geri yüklenir.
    // Şifreler kaydedilmez: yalnızca dosya yolu, durum ve algoritma diske yazılır.
    explicit FileModel(QObject *parent = nullptr, const QString &storageKey = QString());


    int rowCount(const QModelIndex &parent) const;
    QVariant data(const QModelIndex &index, int role) const;
    QHash<int, QByteArray> roleNames() const;


    Q_INVOKABLE void addFile(const QString &filePath, const QString &fileStatus, const QString &fileEncType, const QString &fileEncKey);
    Q_INVOKABLE void removeFile(const QString &filePath);


protected:
    QList<FileItem> m_files;

private:
    void load();
    void save() const;
    QString m_storageKey;


};
#endif // FILEMODEL_H
