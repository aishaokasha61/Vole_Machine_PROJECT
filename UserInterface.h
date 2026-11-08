#pragma once
#include <string>
#include <iostream>
#include "CPU.h"
#include "Memory.h"
#include "Screen.h"

class ConsoleUI {
public:
    int showMenu();
    std::string askFileName();
    int askAddress();
    int askValue();
    int askRunMode();
    bool askExitOrLoad();
    void waitForEnter();
    void showMessage(const std::string& text);
    void displayState(const Memory& mem, const CPU& cpu, const Screen& scr);
};