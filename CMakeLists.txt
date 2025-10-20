cmake_minimum_required(VERSION 3.21)

project(Calculator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.4 REQUIRED COMPONENTS Quick Qml)

qt_standard_project_setup()

qt_add_executable(calculator
    src/main.cpp
)

qt_add_qml_module(calculator
    URI Calculator
    VERSION 1.0
    QML_FILES
        qml/Main.qml
        qml/CalculatorPage.qml
        qml/SecretMenu.qml
        qml/components/KeyButton.qml
    SOURCES
        src/CalculatorEngine.cpp
        src/CalculatorEngine.h
)

target_link_libraries(calculator PRIVATE
    Qt6::Quick
    Qt6::Qml
)

set_target_properties(calculator PROPERTIES
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE TRUE
)


