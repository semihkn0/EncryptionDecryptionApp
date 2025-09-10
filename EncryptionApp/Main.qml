import QtQuick
import QtQuick.Controls
import CustomModels
import EncryptionApp

import "frontend"
import "alerts"


Window {
    id:root
    maximumWidth: 400; maximumHeight: 500
    minimumWidth: 400; minimumHeight: 500

    property string status: "Decrypt"

    property alias encryptedModel: encModel
    property alias decryptedModel: decModel
    property alias encryption: crypto

    onStatusChanged: {
        if(status=="Decrypt"){
            view.model=decModel
        }
        else if(status=="Encrypt"){
            view.model=encModel
        }
        console.log("status değişti")
    }


    Rectangle{
        color: "#D3DFF1";
        anchors.fill: parent

        TopRow{
            id: topRow
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.top: parent.top
            anchors.topMargin: 5
        }

        BottomRow{
            id: bottomRow
            anchors{
                horizontalCenter: parent.horizontalCenter
                bottom: parent.bottom
                bottomMargin: 5
            }
        }

        EncryptedModel {
            id: encModel
        }

        DecryptedModel{
            id: decModel
        }

        Encryption {
            id: crypto
        }

        Connections {
            target: crypto
            function onFileProcessed(outputPath, status, type, key) {
                console.log("File processed:", outputPath, status)
                if (status === "Decrypt") { // Encrypt yapıldı
                    encryptedModel.addFile(outputPath, "Encrypted", type, key);
                } else if (status === "Encrypt") { // Decrypt yapıldı
                    decryptedModel.addFile(outputPath, "Decrypted", type, key);
                }
            }
            function onProcessCompleted(success) {
                if (success) {
                    successAlert.showAlert();
                }
            }
        }

        ListView{
            id: view
            width: parent.width; height: parent.height
            clip: true
            anchors{
                top: topRow.bottom
                bottom: bottomRow.top
                left: topRow.left
                horizontalCenter: topRow.horizontalCenter
                margins: 5
                leftMargin: 15
            }

            model: decModel

            delegate: FileRow {
                filePath: model.filePath
                fileName: model.fileName
                fileStatus: model.fileStatus
                fileEncType: model.fileEncType
                fileEncKey: model.fileEncKey
            }

            ScrollBar.vertical: ScrollBar {
                policy: ScrollBar.AlwaysOn
                width: 8; height: 5
                contentItem: Rectangle {
                    radius: 4
                    color: "#2F80ED"
                }
            }
        }

        AlertDelete {
            id: deleteAlert
            anchors{
                top: root.top
                horizontalCenter: topRow.horizontalCenter
                topMargin: 15
            }
            onAccepted: {
                view.model.removeFile(filePath)
                deleteAlert.visible = false
            }
            onRejected: {
                deleteAlert.visible = false
            }
        }

        AlertSuccess{
            id: successAlert
            anchors{
                top: root.top
                horizontalCenter: topRow.horizontalCenter
                topMargin: 15
            }
        }
    }
}
