import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import "components" as Components

Rectangle {
    id: calculatorPage
    
    property bool secretMode: false
    property int secretSequence: 0
    property bool longPressActive: false
    property var stackView: null
    
    Timer {
        id: longPressTimer
        interval: 4000
        onTriggered: {
            longPressActive = true
            secretSequenceTimer.start()
        }
    }
    
    Timer {
        id: secretSequenceTimer
        interval: 5000
        onTriggered: {
            secretSequence = 0
            longPressActive = false
        }
    }
    
    // Градиентный фон
    gradient: Gradient {
        GradientStop { position: 0.0; color: "#F8F9FA" }
        GradientStop { position: 1.0; color: "#E9ECEF" }
    }
    
    Column {
        anchors.fill: parent
        anchors.margins: 15
        spacing: 15
        
        Rectangle {
            id: displayArea
            width: parent.width
            height: parent.height * 0.28
            color: "#04BFAD"
            radius: 20
            
            // Градиент для красоты
            gradient: Gradient {
                GradientStop { position: 0.0; color: "#04BFAD" }
                GradientStop { position: 1.0; color: "#0889A6" }
            }
            
            // Тень
            Rectangle {
                anchors.fill: parent
                anchors.topMargin: 3
                anchors.leftMargin: 3
                color: "#003B46"
                radius: 20
                z: -1
            }
            
            Column {
                anchors.right: parent.right
                anchors.rightMargin: 25
                anchors.verticalCenter: parent.verticalCenter
                spacing: 8
                
                Text {
                    id: operationText
                    text: calcEngine.lastOperation
                    color: "white"
                    font.family: "Open Sans Semibold"
                    font.pixelSize: 18
                    font.weight: Font.DemiBold
                    opacity: 0.7
                }
                
                Text {
                    id: displayText
                    text: calcEngine.display
                    color: "white"
                    font.family: "Open Sans Semibold"
                    font.pixelSize: 42
                    font.weight: Font.DemiBold
                }
            }
        }
        
        Rectangle {
            id: keyboardArea
            width: parent.width
            height: parent.height * 0.72
            color: "#003B46"
            radius: 20
            
            // Градиент для клавиатуры
            gradient: Gradient {
                GradientStop { position: 0.0; color: "#003B46" }
                GradientStop { position: 1.0; color: "#024873" }
            }
            
            // Тень
            Rectangle {
                anchors.fill: parent
                anchors.topMargin: 3
                anchors.leftMargin: 3
                color: "#001A1F"
                radius: 20
                z: -1
            }
            
            GridLayout {
                anchors.fill: parent
                anchors.margins: 25
                columns: 4
                rowSpacing: 18
                columnSpacing: 18
                
                // Ряд 1: ( +/- % ÷
                Components.KeyButton {
                    buttonText: "("
                    buttonColor: "#6B8E9B"
                    textColor: "#024873"
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    onClicked: handleButtonClick("(")
                }
                
                Components.KeyButton {
                    buttonText: "+/-"
                    buttonColor: "#6B8E9B"
                    textColor: "#024873"
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    onClicked: calcEngine.negate()
                }
                
                Components.KeyButton {
                    buttonText: "%"
                    buttonColor: "#6B8E9B"
                    textColor: "#024873"
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    onClicked: calcEngine.percent()
                }
                
                Components.KeyButton {
                    buttonText: "÷"
                    buttonColor: "#6B8E9B"
                    textColor: "#024873"
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    onClicked: calcEngine.setOperator("/")
                }
                
                // Ряд 2: 7 8 9 ×
                Components.KeyButton {
                    buttonText: "7"
                    buttonColor: "#6B8E9B"
                    textColor: "#024873"
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    onClicked: calcEngine.inputDigit("7")
                }
                
                Components.KeyButton {
                    buttonText: "8"
                    buttonColor: "#6B8E9B"
                    textColor: "#024873"
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    onClicked: calcEngine.inputDigit("8")
                }
                
                Components.KeyButton {
                    buttonText: "9"
                    buttonColor: "#6B8E9B"
                    textColor: "#024873"
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    onClicked: calcEngine.inputDigit("9")
                }
                
                Components.KeyButton {
                    buttonText: "×"
                    buttonColor: "#6B8E9B"
                    textColor: "#024873"
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    onClicked: calcEngine.setOperator("*")
                }
                
                // Ряд 3: 4 5 6 -
                Components.KeyButton {
                    buttonText: "4"
                    buttonColor: "#6B8E9B"
                    textColor: "#024873"
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    onClicked: calcEngine.inputDigit("4")
                }
                
                Components.KeyButton {
                    buttonText: "5"
                    buttonColor: "#6B8E9B"
                    textColor: "#024873"
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    onClicked: calcEngine.inputDigit("5")
                }
                
                Components.KeyButton {
                    buttonText: "6"
                    buttonColor: "#6B8E9B"
                    textColor: "#024873"
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    onClicked: calcEngine.inputDigit("6")
                }
                
                Components.KeyButton {
                    buttonText: "-"
                    buttonColor: "#6B8E9B"
                    textColor: "#024873"
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    onClicked: calcEngine.setOperator("-")
                }
                
                // Ряд 4: 1 2 3 +
                Components.KeyButton {
                    buttonText: "1"
                    buttonColor: "#6B8E9B"
                    textColor: "#024873"
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    onClicked: handleDigitClick("1")
                }
                
                Components.KeyButton {
                    buttonText: "2"
                    buttonColor: "#6B8E9B"
                    textColor: "#024873"
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    onClicked: handleDigitClick("2")
                }
                
                Components.KeyButton {
                    buttonText: "3"
                    buttonColor: "#6B8E9B"
                    textColor: "#024873"
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    onClicked: handleDigitClick("3")
                }
                
                Components.KeyButton {
                    buttonText: "+"
                    buttonColor: "#6B8E9B"
                    textColor: "#024873"
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    onClicked: calcEngine.setOperator("+")
                }
                
                Components.KeyButton {
                    buttonText: "C"
                    buttonColor: "#E74C3C"
                    textColor: "white"
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    onClicked: calcEngine.clearAll()
                }
                
                Components.KeyButton {
                    buttonText: "0"
                    buttonColor: "#6B8E9B"
                    textColor: "#024873"
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    onClicked: calcEngine.inputDigit("0")
                }
                
                Components.KeyButton {
                    buttonText: "."
                    buttonColor: "#6B8E9B"
                    textColor: "#024873"
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    onClicked: calcEngine.inputDot()
                }
                
                Components.KeyButton {
                    id: equalsButton
                    buttonText: "="
                    buttonColor: "#F39C12"
                    textColor: "#024873"
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    
                    onPressed: {
                        longPressTimer.start()
                    }
                    
                    onReleased: {
                        longPressTimer.stop()
                        if (!longPressActive) {
                            calcEngine.equals()
                        }
                    }
                    
                    onClicked: {

                    }
                }
            }
        }
    }
    
    function handleButtonClick(text) {
        if (text === "(" || text === ")") {
            console.log("Brackets aren't supported (yet).")
        }
    }
    
    function handleDigitClick(digit) {
        if (longPressActive) {
            if (digit === "1" && secretSequence === 0) {
                secretSequence = 1
            } else if (digit === "2" && secretSequence === 1) {
                secretSequence = 2
            } else if (digit === "3" && secretSequence === 2) {
                secretSequence = 0
                longPressActive = false
                longPressTimer.stop()
                secretSequenceTimer.stop()
                var secretComponent = Qt.createComponent("qrc:/Calculator/qml/SecretMenu.qml")
                if (secretComponent.status === Component.Ready) {
                    var secretPage = secretComponent.createObject(parent, {"stackView": stackView})
                    stackView.push(secretPage)
                }
            } else {
                secretSequence = 0
            }
        } else {
            calcEngine.inputDigit(digit)
        }
    }
}
