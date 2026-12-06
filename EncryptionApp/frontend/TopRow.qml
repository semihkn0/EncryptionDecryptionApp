import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import QtQuick.Dialogs
import EncryptionApp 1.0
Item {
    id: topRow
    width: 392
    height: 132
    property string key: ""
    property string encType: "Aes"




    Rectangle{
        anchors.fill: parent
        color: "transparent"



        Rectangle{
            id: openFolder
            width: 140 ;height: 25
            radius: 6
            border.width: openMouseArea.containsMouse ? 2 : 0
            border.color: openMouseArea.containsMouse ? "#1876EF" : "white"
            anchors{
                top: parent.top
                left: parent.left
                margins: 5
            }
            Text{
                anchors.centerIn: parent
                text: "Open Output Folder"
                font.pixelSize: 13
                font.bold: true
            }
            MouseArea{
                id: openMouseArea


                hoverEnabled: true
                anchors.fill: parent
                onClicked: crypto.openFolder()
            }
        }

        ComboBox{
            id: typeBox
            width: 90 ;height: 25
            // Çözerken algoritma dosyanın başlığından okunur; seçim yalnızca şifrelerken önemli
            enabled: root.status === "Decrypt"

            anchors{
                verticalCenter: openFolder.verticalCenter
                horizontalCenter: parent.horizontalCenter
            }
            model: ListModel {
                id: model
                ListElement { text: "Aes" }
                ListElement { text: "Blowfish"}
                ListElement { text: "3DES" }
            }
            onCurrentTextChanged: {
                if(currentText === "Aes"){
                    encType= "Aes"
                }
                else if(currentText === "Blowfish"){
                    encType= "Blowfish"
                }
                else if(currentText === "3DES"){
                    encType= "3DES"
                }
            }
        }

        TextField {
            id: keyField
            width: 292
            anchors {
                top: typeBox.bottom
                topMargin: 10
                horizontalCenter: parent.horizontalCenter
            }

            // Şifre: anahtar C++ tarafında PBKDF2 ile bu şifreden türetilir (hex gerekmez)
            placeholderText: "Enter password (min. " + crypto.minPasswordLength + " characters)"
            echoMode: showPassword.checked ? TextInput.Normal : TextInput.Password
            rightPadding: showPassword.width + 8

            Text {
                id: showPassword
                property bool checked: false
                anchors { right: parent.right; rightMargin: 6; verticalCenter: parent.verticalCenter }
                text: checked ? "Hide" : "Show"
                font.pixelSize: 11
                color: "#1876EF"
                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: showPassword.checked = !showPassword.checked
                }
            }

            onTextEdited: topRow.key = text
        }


        // Çıktı klasörü: seçilmemişse dosya, orijinalinin yanına yazılır.
        FolderDialog {
            id: folderDialog
            title: "Select output folder"
            onAccepted: crypto.setOutputFolder(selectedFolder)
        }

        Row {
            id: outputRow
            spacing: 6
            anchors {
                top: keyField.bottom
                topMargin: 6
                horizontalCenter: parent.horizontalCenter
            }

            Text {
                width: 210
                elide: Text.ElideMiddle
                anchors.verticalCenter: parent.verticalCenter
                font.pixelSize: 12
                color: "#333333"
                text: "Output: " + (crypto.outputFolder !== "" ? crypto.outputFolder
                                                               : "same folder as the file")
            }
            Text {
                anchors.verticalCenter: parent.verticalCenter
                text: "Change"
                font.pixelSize: 12
                font.bold: true
                font.underline: true
                color: "#1876EF"
                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: folderDialog.open()
                }
            }
            Text {
                visible: crypto.outputFolder !== ""
                anchors.verticalCenter: parent.verticalCenter
                text: "Reset"
                font.pixelSize: 12
                font.underline: true
                color: "#9E9E9E"
                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: crypto.clearOutputFolder()
                }
            }
        }

        Image{
            width: 19; height: 19
            source: "qrc:/image/image/crosstop.png"

            anchors{
                top: parent.top
                right: parent.right
                margins: 5
            }

            MouseArea{
                anchors.fill: parent
                onClicked: {
                    close()
                }
            }
        }

        Switch {
            id: modeSwitch
            visible: true
            anchors{
                top: outputRow.bottom
                topMargin: 8
                horizontalCenter:  parent.horizontalCenter
            }
            checked: true
            background: Rectangle {
                radius: height / 2
                color: "#1876EF"
            }

            indicator: Rectangle {
                width: parent.height - 5; height: parent.height - 4
                radius: (parent.height - 4) / 2
                color: "white"
                border.color: "#9E9E9E"
                x: modeSwitch.checked ? parent.width - width - 2 : 2
                y: 2
                Behavior on x {
                    NumberAnimation { duration: 50; easing.type: Easing.InOutQuad }
                }
            }
            onClicked: {
                if(status=="Decrypt"){
                    status= "Encrypt"
                }
                else{
                    status="Decrypt"
                }
            }
        }


        Rectangle {
            width: 126; height: 26
            color: "white"
            radius: 6
            anchors{
                left: parent.left
                leftMargin: 38
                top: outputRow.bottom
                topMargin: 8
            }
            border.width: modeSwitch.checked ? 0 : 2
            border.color: "#1876EF"


            Text {
                id: encryptText
                anchors.centerIn: parent
                text: "Encrypted Files"
                font.pixelSize: 13
                font.bold: true
                color : modeSwitch.checked ? "#9E9E9E" : "black"
            }

            MouseArea{
                anchors.fill: parent
                onClicked: {
                    modeSwitch.checked = false
                    status= "Encrypt"
                }
            }
        }

        Rectangle {
            width: 126; height: 26
            visible: true
            color: "white"
            radius: 6
            anchors{
                right: parent.right
                rightMargin: 38
                top: outputRow.bottom
                topMargin: 8
            }
            border.width: modeSwitch.checked ? 2 : 0
            border.color: "#1876EF"

            Text {
                id: decryptText
                anchors.centerIn: parent
                text: "Decrypted Files"
                font.pixelSize: 13
                font.bold: true
                color : modeSwitch.checked ? "black" : "#9E9E9E"
            }

            MouseArea{
                anchors.fill: parent
                onClicked: {
                    modeSwitch.checked = true
                    status= "Decrypt"
                }
            }
        }
    }
}

