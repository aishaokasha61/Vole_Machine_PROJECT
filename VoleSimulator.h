#pragma once
#include "Memory.h"
#include "CPU.h"
#include "Screen.h"
#include "ConsoleUI.h"

class VoleSimulator {
private:
    Memory memory;
    CPU cpu;
    Screen screen;
    ConsoleUI ui;

    void loadProgram();
    void overwriteValue();
    void runAtOnce();
    void runStepByStep();

public:
    void start();
};