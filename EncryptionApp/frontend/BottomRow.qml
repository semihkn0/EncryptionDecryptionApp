import QtQuick
import QtQuick.Window
import QtQuick.Dialogs
import QtQuick.Controls


Item {
    width: 342; height: 78
    Rectangle{
        id: bottomRow

        width: parent.width; height: parent.height
        color: (mouseArea.containsMouse ? "#C8D9CF" : (dropArea.containsDrag ? "lightblue" : "white"))

        radius: 8
        border.width: 2
        border.color: "#BDBDBD"

        FileDialog{
            id:fileDialog
            title: "Select File"
            currentFolder: "file:///C:/Users/semih/Desktop/"
            nameFilters: ["Text File (*.txt)"]
            onAccepted:{
                var filePath = selectedFile.toString()
                view.model.addFile(filePath, status, topRow.encType, topRow.key)
            }
        }

        MouseArea{
            id: mouseArea
            anchors.fill: parent
            hoverEnabled: true
            onClicked: {
                fileDialog.open()
            }
        }

        DropArea {
            id: dropArea
            anchors.fill: parent
            onDropped: function(drop){
                if (drop.hasUrls) {
                    for (var i = 0; i < drop.urls.length; i++) {
                        var filePath = drop.urls[i].toString()
                        if (filePath.endsWith(".txt")) {
                            view.model.addFile(filePath, status, topRow.encType, topRow.key)
                        } else {
                            console.log("Wrong file type.")
                        }
                    }
                }
            }
        }

        Image {
            anchors{
                left: parent.left
                leftMargin: 39
                verticalCenter: parent.verticalCenter
            }
            id: uploadImage
            source: "qrc:/image/image/upload.png"
            width: 39; height: 42
        }

        Row {
            anchors.centerIn: parent
            spacing: 0
            Text {
                text: "Choose a file"
                font.bold: true
                font.pixelSize: 12
            }
            Text {
                text: " or drag it here"
                font.bold: false
                font.pixelSize: 12
            }
        }
    }
}
