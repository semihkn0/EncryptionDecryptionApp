import QtQuick
import QtQuick.Controls
import CustomModels

import "frontend"
import "alerts"


Window {
    id:root
    maximumWidth: 400; maximumHeight: 500
    minimumWidth: 400; minimumHeight: 500

    property string status: "Decrypt"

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
    }
}
