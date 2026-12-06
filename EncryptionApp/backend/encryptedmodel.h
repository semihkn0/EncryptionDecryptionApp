#ifndef ENCRYPTEDMODEL_H
#define ENCRYPTEDMODEL_H

#include "filemodel.h"

class EncryptedModel : public FileModel
{
    Q_OBJECT
public:
    explicit EncryptedModel(QObject *parent = nullptr): FileModel(parent, QStringLiteral("encryptedFiles")){}
};

#endif // ENCRYPTEDMODEL_H
