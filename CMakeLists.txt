cmake_minimum_required(VERSION 4.0)
project(Vole_Machine_PROJECT)

set(CMAKE_CXX_STANDARD 20)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

# Enable Qt's automatic code generation
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

add_executable(Vole_Machine_PROJECT
        main.cpp
        HexUtils.cpp
        FileParser.cpp
        Screen.cpp
        Memory.cpp
        Memory.h
        Instruction.cpp
        CPU.cpp
        UserInterface.cpp
        VoleSimulator.cpp
        MainWindow.cpp
        MainWindow.h
)

target_link_libraries(Vole_Machine_PROJECT PRIVATE Qt6::Widgets)