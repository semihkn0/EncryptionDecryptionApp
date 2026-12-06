#include "filemodel.h"
#include <QFileInfo>
#include <QSettings>
#include <QUrl>

namespace {
QString toLocal(const QString &filePath)
{
    return filePath.startsWith("file:") ? QUrl(filePath).toLocalFile() : filePath;
}
} // namespace

FileModel::FileModel(QObject *parent, const QString &storageKey)
    : QAbstractListModel{parent}
    , m_storageKey(storageKey)
{
    load();
}

void FileModel::load()
{
    if (m_storageKey.isEmpty())
        return;
    QSettings settings;
    const int n = settings.beginReadArray(m_storageKey);
    for (int i = 0; i < n; ++i) {
        settings.setArrayIndex(i);
        const QString path = settings.value("path").toString();
        // Bu arada silinmiş/taşınmış dosyalar listeye geri gelmez
        if (!QFileInfo(toLocal(path)).isFile())
            continue;
        m_files.append({path, QFileInfo(toLocal(path)).fileName(), settings.value("status").toString(),
                        settings.value("type").toString(), QString()});
    }
    settings.endArray();
}

void FileModel::save() const
{
    if (m_storageKey.isEmpty())
        return;
    QSettings settings;
    settings.remove(m_storageKey);
    settings.beginWriteArray(m_storageKey, m_files.size());
    for (int i = 0; i < m_files.size(); ++i) {
        settings.setArrayIndex(i);
        settings.setValue("path", m_files[i].filePath);
        settings.setValue("status", m_files[i].fileStatus);
        settings.setValue("type", m_files[i].fileEncType);
        // fileEncKey bilerek kaydedilmiyor
    }
    settings.endArray();
}

int FileModel::rowCount(const QModelIndex &parent)const{
    if(parent.isValid())
        return 0;
    return m_files.count();
}
QVariant FileModel::data(const QModelIndex &index, int role)const{
    if(!index.isValid() || index.row() < 0 || index.row()>= m_files.size())
        return QVariant();

    const FileItem &item = m_files.at(index.row());
    if(role==FilePathRole)
        return item.filePath;
    else if(role==FileNameRole)
        return item.fileName;
    else if(role==FileStatusRole)
        return item.fileStatus;
    else if(role==FileEncTypeRole)
        return item.fileEncType;
    else if(role==FileEncKeyRole)
        return item.fileEncKey;
    return QVariant();
}
QHash<int, QByteArray> FileModel::roleNames() const{
    QHash<int,QByteArray> roles;
    roles[FilePathRole]= "filePath";
    roles[FileNameRole]= "fileName";
    roles[FileStatusRole]= "fileStatus";
    roles[FileEncTypeRole]= "fileEncType";
    roles[FileEncKeyRole]= "fileEncKey";
    return roles;
}


void FileModel::addFile(const QString &filePath, const QString &fileStatus, const QString &fileEncType, const QString &fileEncKey)
{
    const QFileInfo info(toLocal(filePath));

    // Aynı dosya zaten listedeyse yeni satır açma, bilgilerini güncelle
    for (int i = 0; i < m_files.size(); ++i) {
        if (QFileInfo(toLocal(m_files[i].filePath)) == info) {
            m_files[i].fileStatus = fileStatus;
            m_files[i].fileEncType = fileEncType;
            m_files[i].fileEncKey = fileEncKey;
            emit dataChanged(index(i), index(i));
            save();
            return;
        }
    }

    beginInsertRows(QModelIndex(), m_files.size(), m_files.size());
    m_files.append({filePath, info.fileName(), fileStatus, fileEncType, fileEncKey});
    endInsertRows();
    save();
}

void FileModel::removeFile(const QString &filePath)
{
    for(int i=0; i<m_files.size(); ++i){
        if(m_files.at(i).filePath== filePath){
            beginRemoveRows(QModelIndex(), i, i);
            m_files.removeAt(i);
            endRemoveRows();
            save();
            break;
        }
    }
}
