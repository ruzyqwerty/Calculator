import QtQuick 2.15
import QtQuick.Controls 2.15

Button {
    id: button
    
    property string buttonText: ""
    property color buttonColor: "#6B8E9B"
    property color textColor: "#024873"
    property bool isSpecial: false
    
    signal buttonClicked(string text)
    
    width: 75
    height: 75
    
    background: Rectangle {
        color: button.pressed ? "#F7E425" : buttonColor
        radius: 37
        
        // Градиент для обычных кнопок
        gradient: Gradient {
            GradientStop { 
                position: 0.0; 
                color: button.pressed ? "#F7E425" : Qt.lighter(buttonColor, 1.1) 
            }
            GradientStop { 
                position: 1.0; 
                color: button.pressed ? "#F7E425" : Qt.darker(buttonColor, 1.1) 
            }
        }
        
        // Тень кнопки
        Rectangle {
            anchors.fill: parent
            anchors.topMargin: 2
            anchors.leftMargin: 2
            color: Qt.darker(buttonColor, 1.3)
            radius: 37
            z: -1
            opacity: button.pressed ? 0 : 0.3
        }
        
        // Эффект свечения для кнопки =
        Rectangle {
            anchors.fill: parent
            anchors.margins: -3
            color: buttonColor
            radius: 40
            z: -2
            opacity: button.pressed ? 0.4 : 0
            visible: buttonColor === "#F39C12"
            
            Behavior on opacity {
                NumberAnimation { duration: 200 }
            }
        }
        
        Behavior on color {
            ColorAnimation { duration: 150 }
        }
        
        Behavior on opacity {
            NumberAnimation { duration: 150 }
        }
    }
    
    contentItem: Text {
        text: buttonText
        font.family: "Open Sans Semibold"
        font.pixelSize: 24
        font.weight: Font.DemiBold
        color: textColor
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
    }
    
    onClicked: {
        buttonClicked(buttonText)
    }
}
