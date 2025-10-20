import QtQuick 2.15
import QtQuick.Controls 2.15

ApplicationWindow {
    id: win
    width: 360
    height: 640
    visible: true
    title: "Calculator"

    StackView {
        id: stack
        anchors.fill: parent
        initialItem: calculatorPage
    }
    
    CalculatorPage {
        id: calculatorPage
        stackView: stack
        anchors.fill: parent
    }
}


