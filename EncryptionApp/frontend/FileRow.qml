import QtQml
import QtQuick
import QtQuick.Controls
import QtCore
Item {
    id: fileRow
    width: 350; height: 64
    property string filePath: ""
    property string fileName: ""
    property string fileStatus: ""
    property string fileEncType: ""
    property string fileEncKey: ""

    Rectangle{
        width: 350; height: 64
        color: "transparent"
        anchors.top: parent.top
        anchors.topMargin: 10
        Image {
            id: fileIcon

            anchors{
                left: parent.left
                leftMargin: 4
                topMargin: 2
            }
            source: "qrc:/image/image/fileicon.png"
            width: 31; height: 43
        }

        Text {
            id: nameViewer
            clip: true
            width: 165
            elide: Text.ElideRight
            anchors{
                left: fileIcon.right
                leftMargin: 20
                topMargin: 2
            }

            text: fileName
            font.bold: true
            font.pixelSize:13
        }

        Text {
            id: statusViewer
            anchors{
                right: parent.right
                rightMargin: 60
                topMargin: 2
            }

            text: fileStatus == "Decrypt" ? "Decrypted" : "Encrypted"
            font.pixelSize: 12
            font.bold: true
            color: status == "Encrypt" ? "green" : "red"
        }

        Rectangle {
            id: processFolder
            width: 94; height: 22
            radius: 4
            color: "#4877BD"

            anchors{
                horizontalCenter: statusViewer.horizontalCenter
                bottom: parent.bottom
                bottomMargin: 20
            }

            Text {
                anchors.centerIn: parent
                text: status=== "Decrypt" ? "Encrypt File": "Decrypt File"
                color: "white"
                font.pixelSize: 12
            }


            MouseArea {
                anchors.fill: parent
                onClicked: {
                    let cleanFilePath = Qt.resolvedUrl(fileRow.filePath).toString().replace("file:///", "")

                    crypto.processFile(cleanFilePath, fileEncKey, fileEncType, root.status)
                }
            }
        }



        Text{
            id: encTypeViewer
            anchors{
                top: nameViewer.bottom
                topMargin: 0
                left: nameViewer.left
                leftMargin: 10
            }

            text: fileEncType
            color: "black"
            font.pixelSize: 12
            font.bold: true
        }

        Text{
            id: encKeyViewer
            visible: status === "Encrypt" ? true : false
            width: 150
            elide: Text.ElideRight

            text: fileEncKey
            MouseArea {
                anchors.fill: parent
                hoverEnabled: true

                ToolTip {
                    visible: parent.containsMouse && status === "Encrypt"
                    text: fileEncKey
                }
            }

            anchors{
                top: nameViewer.bottom
                topMargin: 12
                left: nameViewer.left
                leftMargin: 10
            }

            color: "black"
            font.pixelSize: 12
            font.bold: true
        }



        Rectangle{
            id: deleteFolder
            width: 12; height: 12
            color: "transparent"

            anchors{
                top: parent.top
                right: parent.right
                rightMargin: 7
            }

            Image {
                source: "qrc:/image/image/cross.png"
            }
            MouseArea{
                anchors.fill: parent
                onClicked:{
                    deleteAlert.filePath= filePath
                    deleteAlert.visible = true
                }
            }
        }

        Rectangle {
            anchors{
                left: parent.left
                right: parent.right
                bottom: parent.bottom
                bottomMargin: 10
            }
            height: 2
            color: "#BDBDBD"
        }
    }
}

