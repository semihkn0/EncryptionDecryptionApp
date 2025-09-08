#ifndef FILEITEM_H
#define FILEITEM_H

#include <QQuickItem>
#include <QString>

struct FileItem {
    QString filePath;
    QString fileName;
    QString fileStatus;
    QString fileEncType;
};

#endif // FILEITEM_H
