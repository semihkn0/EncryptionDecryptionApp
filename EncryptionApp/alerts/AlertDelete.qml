import QtQuick
import QtQuick.Controls.Basic


Rectangle{
    id: deleteDialog
    property string filePath: ""
    width: 330; height: 76
    radius: 8
    color:"#E7DED6"
    visible: false

    signal accepted()
    signal rejected()

    Image{
        id: image
        width: 24; height: 23
        source: "qrc:/image/image/yellowWarning.png"

        anchors{
            top: parent.top
            left: parent.left
            margins: 16
        }
    }

    Text {
        text: "Are you sure you want to remove this file?"
        color: "#F2994A"
        font.pixelSize: 12
        anchors{
            top: parent.top
            left: image.right
            topMargin: 16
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
                deleteDialog.rejected()
            }
        }
    }

    Rectangle{
        id: yesButton
        width: 59; height: 22
        color: "#F2994A"
        radius: 4
        anchors{
            bottom: parent.bottom
            left:parent.left
            leftMargin: 90
            bottomMargin: 12
        }
        Text{
            font.pixelSize: 12
            color: "white"
            anchors.centerIn: parent
            text:"Yes"
        }
        MouseArea{
            anchors.fill: parent
            onClicked: {
                deleteDialog.accepted()
            }
        }
    }

    Rectangle{
        id: noButton
        width: 59; height: 22
        color: "#F2994A"
        radius: 4
        anchors{
            bottom: parent.bottom
            right: parent.right
            rightMargin: 90
            bottomMargin: 12
        }
        Text{
            font.pixelSize: 12
            color: "white"
            anchors.centerIn: parent
            text:"No"
        }
        MouseArea{
            anchors.fill: parent
            onClicked: {
                deleteDialog.rejected()
            }
        }
    }
}
