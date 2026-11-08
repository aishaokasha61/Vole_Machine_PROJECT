cmake_minimum_required(VERSION 4.0)
project(Vole_Machine_PROJECT)

set(CMAKE_CXX_STANDARD 20)

add_executable(Vole_Machine_PROJECT main.cpp HexUtils.cpp FileParser.cpp Screen.cpp
        Memory.cpp
        Memory.h  Instruction.cpp
        CPU.cpp
        UserInterface.cpp
        VoleSimulator.cpp)
