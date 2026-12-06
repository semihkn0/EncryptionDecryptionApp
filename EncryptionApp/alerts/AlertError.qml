import QtQuick
import QtQuick.Controls.Basic


Rectangle{
    id: alert
    width: 330; height: 68
    radius: 8
    color:"#E6D0D0"
    visible: false

    property string errorMessage: ""


    function showAlert(message) {
        errorMessage= message
        alert.visible = true
        hideTimer.restart()
    }

    Timer {
        id: hideTimer
        interval: 5000
        onTriggered: alert.visible = false
    }

    Image{
        id: image
        width: 24; height: 24
        source: "qrc:/image/image/error.png"
        anchors{
            top: parent.top
            left: parent.left
            margins: 16
        }
    }

    Text {
        id: error
        text: "Something wrong!"
        color: "red"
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
        text: errorMessage
        font.pixelSize: 12
        color: "red"
        anchors{
            top: error.bottom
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
