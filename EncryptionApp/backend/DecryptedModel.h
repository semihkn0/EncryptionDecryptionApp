#ifndef DECRYPTEDMODEL_H
#define DECRYPTEDMODEL_H

#include "filemodel.h"

class DecryptedModel : public FileModel
{
    Q_OBJECT
public:
    explicit DecryptedModel(QObject *parent = nullptr): FileModel(parent){}
};

#endif // DECRYPTEDMODEL_H
