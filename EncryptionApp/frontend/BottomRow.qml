import QtQuick
import QtQuick.Window
import QtQuick.Dialogs
import QtCore


Item {
    width: 342; height: 78
    Rectangle{
        id: bottomRow

        width: parent.width; height: parent.height
        color: (mouseArea.containsMouse ? "#C8D9CF" : (dropArea.containsDrag ? "lightblue" : "white"))

        radius: 8
        border.width: 2
        border.color: "#BDBDBD"

        // Dosya ekleme kuralları tek yerde: hem seçim penceresi hem sürükle-bırak kullanır.
        function isValidKey(key) {
            return key.length >= crypto.minPasswordLength
        }

        function addFiles(urls) {
            if (!isValidKey(topRow.key)) {
                errorAlert.showAlert("Password must be at least " + crypto.minPasswordLength + " characters")
                return
            }
            for (var i = 0; i < urls.length; i++) {
                var filePath = urls[i].toString()
                // "Encrypted Files" listesindeki dosyalar çözülecek: sadece .enc kabul edilir.
                // "Decrypted Files" listesine her dosya türü eklenebilir.
                var type = topRow.encType
                if (status === "Encrypt") {
                    // Algoritma dosyanın başlığından okunur
                    type = crypto.algorithmOf(filePath)
                    if (type === "") {
                        errorAlert.showAlert("Not an EncryptionApp file: " + decodeURIComponent(filePath.split("/").pop()))
                        continue
                    }
                }
                view.model.addFile(filePath, status, type, topRow.key)
            }
        }

        FileDialog {
            id: fileDialog
            title: status === "Decrypt" ? "Select files to encrypt" : "Select .enc files to decrypt"
            fileMode: FileDialog.OpenFiles
            currentFolder: StandardPaths.standardLocations(StandardPaths.DocumentsLocation)[0]
            nameFilters: status === "Decrypt" ? ["All files (*)"]
                                              : ["Encrypted files (*.enc)", "All files (*)"]
            onAccepted: bottomRow.addFiles(selectedFiles)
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
            onDropped: function(drop) {
                if (drop.hasUrls)
                    bottomRow.addFiles(drop.urls)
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
