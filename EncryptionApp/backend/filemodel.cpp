#include "filemodel.h"
#include <QFileInfo>


FileModel::FileModel(QObject *parent)
    : QAbstractListModel{parent}
{}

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
    QFileInfo info(filePath);

    beginInsertRows(QModelIndex(), m_files.size(), m_files.size());
    m_files.append({filePath, info.fileName(), fileStatus, fileEncType, fileEncKey});
    endInsertRows();
}

void FileModel::removeFile(const QString &filePath)
{
    for(int i=0; i<m_files.size(); ++i){
        if(m_files.at(i).filePath== filePath){
            beginRemoveRows(QModelIndex(), i, i);
            m_files.removeAt(i);
            endRemoveRows();
            break;
        }
    }
}
