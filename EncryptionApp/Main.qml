import QtQuick
import QtQuick.Controls.Basic
import CustomModels
import EncryptionApp

import "frontend"
import "alerts"


Window {
    id:root
    visible: true
    title: "EncryptionApp"
    maximumWidth: 400; maximumHeight: 528
    minimumWidth: 400; minimumHeight: 528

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
                if (status === "Decrypt") {
                    encryptedModel.addFile(outputPath, "Encrypted", type, key)
                }
                else if (status === "Encrypt") {
                    decryptedModel.addFile(outputPath, "Decrypted", type, key)
                }
            }
            function onProcessCompleted(success, message) {
                if (success) {
                    successAlert.showAlert(message)
                }
                else{
                    errorAlert.showAlert(message)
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

        // Arka planda dosya işlenirken: ilerleme kartı. Altındaki listeye tıklamayı engeller.
        Rectangle {
            id: busyOverlay
            visible: crypto.busy
            anchors.fill: view
            color: "#B3D3DFF1"

            MouseArea { anchors.fill: parent }

            Rectangle {
                anchors.centerIn: parent
                width: 300; height: 74
                radius: 8
                color: "white"
                border.color: "#BDBDBD"

                Column {
                    anchors.centerIn: parent
                    spacing: 8
                    Text {
                        width: 260
                        elide: Text.ElideMiddle
                        horizontalAlignment: Text.AlignHCenter
                        font.pixelSize: 12
                        font.bold: true
                        // İlk anlarda anahtar PBKDF2 ile türetiliyor; ilerleme henüz 0
                        text: crypto.busyText + (crypto.progress > 0 ? "  " + Math.round(crypto.progress * 100) + "%"
                                                                     : "  (deriving key…)")
                    }
                    ProgressBar {
                        width: 260
                        from: 0; to: 1
                        value: crypto.progress
                        indeterminate: crypto.progress === 0
                        palette.dark: "#2F80ED"
                    }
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

        AlertError{
            id: errorAlert
            anchors{
                top: root.top
                horizontalCenter: topRow.horizontalCenter
                topMargin: 15
            }
        }
    }
}
