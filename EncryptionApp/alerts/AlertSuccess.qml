import QtQuick
import QtQuick.Controls.Basic


Rectangle{
    id: alert
    width: 330; height: 68
    radius: 8
    color:"#C8D9CF"
    visible: false

    property string successMessage: ""

    function showAlert(message) {
        successMessage= message
        alert.visible = true
        hideTimer.restart()

    }

    Timer {
        id: hideTimer
        interval: 2000
        onTriggered: alert.visible = false
    }

    Image{
        id: image
        width: 24; height: 24
        source: "qrc:/image/image/greenCheckMark.png"
        anchors{
            top: parent.top
            left: parent.left
            margins: 16
        }
    }

    Text {
        id: success
        text: "Success!"
        color: "#219653"
        font.bold: true
        font.pixelSize: 14
        anchors{
            top: parent.top
            left: image.right
            topMargin: 16
            leftMargin: 12
        }
    }

    Text {
        text: successMessage
        font.pixelSize: 12
        color: "#219653"
        anchors{
            top: success.bottom
            left: image.right
            topMargin: 4
            leftMargin: 12
        }
    }

    Image {
        width:9 ; height:9
        source: "qrc:/image/image/cross.png"
        anchors{
            top: parent.top
            right: parent.right
            margins: 16
        }
        MouseArea{
            anchors.fill: parent
            onClicked: {
                alert.visible= false
            }
        }
    }
}
