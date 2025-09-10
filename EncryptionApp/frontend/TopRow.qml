import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: topRow
    width: 392
    height: 104
    property string key: "1234567890abcdef"
    property string encType: "Aes"


    Rectangle{
        anchors.fill: parent
        color: "transparent"

        ComboBox{
            id: checkBox
            anchors{
                top: parent.top
                horizontalCenter: parent.horizontalCenter
            }
            model: ListModel {
                id: model
                ListElement { text: "Aes" }
                ListElement { text: "Blowfish"}
                ListElement { text: "3 Des" }

            }
            onCurrentTextChanged: {
                if(currentText === "Aes"){
                    encType= "Aes"
                }
                else if(currentText === "3 Des"){
                    encType= "3 Des"
                }
                else if(currentText === "Blowfish"){
                    encType= "Blowfish"
                }
            }
        }

        TextField {
            id: keyField
            width: 292
            anchors {
                top: checkBox.bottom
                topMargin: 10
                horizontalCenter: parent.horizontalCenter
            }

            placeholderText: encType === "Aes" ? " Enter 16 char AES key default is: 1234567890abcdef" :
                             encType === "Blowfish" ? "Enter Blowfish key (Key must be a multiple of 8 bit)" :
                             encType === "3 Des" ? "Enter 3 Des key" :
                             "Enter key"

            validator: RegularExpressionValidator {
                regularExpression:  encType === "Aes" ? /^[0-9A-Fa-f]{0,16}$/ :
                                    encType === "Blowfish" ? /^[0-9A-Fa-f]{8,112}$/ :
                                    encType === "3 Des" ? /^[0-9A-Fa-f]{0,16}$/ :
                                    /.*/
            }

            onAccepted: topRow.key = text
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
                top: keyField.bottom
                topMargin: 10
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
                top: keyField.bottom
                topMargin: 10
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
                top: keyField.bottom
                topMargin: 10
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

