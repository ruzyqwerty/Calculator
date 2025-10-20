import QtQuick 2.15
import QtQuick.Controls 2.15

Page {
    id: secretMenuPage
    
    property var stackView: null
    
    background: Rectangle {
        color: "#F5F5F5"
    }
    
    Column {
        anchors.centerIn: parent
        spacing: 30
        
        Text {
            text: "Secren menu"
            font.family: "Open Sans Semibold"
            font.pixelSize: 32
            font.weight: Font.DemiBold
            color: "#024873"
            anchors.horizontalCenter: parent.horizontalCenter
        }
        
        Button {
            text: "Back"
            font.family: "Open Sans Semibold"
            font.pixelSize: 20
            font.weight: Font.DemiBold
            
            background: Rectangle {
                color: parent.pressed ? Qt.darker("#04BFAD", 1.2) : "#04BFAD"
                radius: 25
                border.width: 0
            }
            
            contentItem: Text {
                text: parent.text
                font: parent.font
                color: "white"
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }
            
            width: 150
            height: 50
            
            onClicked: {
                stackView.pop()
            }
        }
    }
}
