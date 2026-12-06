import QtQml
import QtQuick
import QtQuick.Controls.Basic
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
                    // Şifreler diske kaydedilmez: önceki oturumdan kalan dosyalarda
                    // üstteki şifre alanına yazılan şifre kullanılır.
                    var password = fileEncKey !== "" ? fileEncKey : topRow.key
                    if (password === "") {
                        errorAlert.showAlert("Enter the password above, then try again")
                        return
                    }
                    // Yol çevirisi C++ tarafında (QUrl::toLocalFile) yapılıyor
                    crypto.processFile(fileRow.filePath, password, fileEncType, root.status)
                }
            }
        }



        Text{
            id: encTypeViewer
            anchors{
                top: nameViewer.bottom
                left: nameViewer.left
            }

            text: fileEncType
            color: "gray"
            font.pixelSize: 12
            font.bold: true
        }

        Text{
            id: encKeyViewer
            // Anahtar varsayılan olarak maskeli; tıklayınca gösterilir/gizlenir.
            property bool revealed: false
            width: 150
            elide: Text.ElideRight

            text: fileEncKey === "" ? "password not saved"
                                    : revealed ? fileEncKey : "•".repeat(Math.min(fileEncKey.length, 16))
            font.italic: fileEncKey === ""
            MouseArea {
                anchors.fill: parent
                hoverEnabled: true
                enabled: fileEncKey !== ""
                cursorShape: Qt.PointingHandCursor
                onClicked: encKeyViewer.revealed = !encKeyViewer.revealed

                ToolTip {
                    visible: parent.containsMouse
                    text: encKeyViewer.revealed ? "Click to hide password" : "Click to show password"
                }
            }

            anchors{
                top: nameViewer.bottom
                topMargin: 12
                left: nameViewer.left
            }

            color: "gray"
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

