import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: topRow
    width: 392
    height: 64
    property string aesKey: "1234567890abcdef"


    Rectangle{
        anchors.fill: parent
        color: "transparent"

        TextField {
            id: keyField
            width: 292
            anchors.horizontalCenter: parent.horizontalCenter
            placeholderText: qsTr(" Enter 16-byte key default is: 1234567890abcdef")
            onAccepted: topRow.aesKey = text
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
            anchors{
                top: parent.top
                topMargin: 30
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
                top: parent.top
                topMargin: 30
            }
            border.width: modeSwitch.checked ? 0 : 2
            border.color: "#1876EF"


            Text {
                id: encryptText
                anchors.centerIn: parent
                text: "Encrypt"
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
            color: "white"
            radius: 6
            anchors{
                right: parent.right
                rightMargin: 38
                top: parent.top
                topMargin: 30
            }
            border.width: modeSwitch.checked ? 2 : 0
            border.color: "#1876EF"

            Text {
                id: decryptText
                anchors.centerIn: parent
                text: "Decrypt"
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

