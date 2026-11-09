#pragma once
#include "Memory.h"
#include "CPU.h"
#include "Screen.h"
#include "UserInterface.h" // Fixed: Changed from ConsoleUI.h if that was the old name
#include "FileParser.h"
#include <string>

class VoleSimulator {
private:
    Memory memory;
    CPU cpu;
    Screen screen;
    FileParser parser;
    ConsoleUI ui;

    void loadProgram();
    void overwriteValue();
    void runAtOnce();
    void runStepByStep();

public:
    VoleSimulator();

    void start();

    Memory& getMemory() { return memory; }
    CPU& getCPU() { return cpu; }
    Screen& getScreen() { return screen; }

    bool loadProgramFromFile(const std::string& filename, int startAddress);
    void executeOneStep();
    void runAll();
    void resetMachine();
};