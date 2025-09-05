#ifndef ENCRYPTEDMODEL_H
#define ENCRYPTEDMODEL_H

#include "filemodel.h"

class EncryptedModel : public FileModel
{
    Q_OBJECT
public:
    explicit EncryptedModel(QObject *parent = nullptr): FileModel(parent){}
};

#endif // ENCRYPTEDMODEL_H
