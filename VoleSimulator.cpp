#include "VoleSimulator.h"
#include <cstdint>

void VoleSimulator::start() {
    bool running = true;
    while (running) {
        int choice = ui.showMenu();
        if (choice == 1) {
            loadProgram();
        }
        else if (choice == 2) {
            overwriteValue();
        }
        else if (choice == 3) {
            int mode = ui.askRunMode();
            if (mode == 1) runAtOnce();
            else if (mode == 2) runStepByStep();
        }
        else if (choice == 4) {
            running = false;
        }
    }
}

void VoleSimulator::loadProgram() {
    std::string fileName = ui.askFileName();
    int address = ui.askAddress();

    if (memory.loadProgram(fileName, address)) {
        ui.showMessage("Success");
    }
    else {
        ui.showMessage("Failed");
    }
    ui.displayState(memory, cpu, screen);
}

void VoleSimulator::overwriteValue() {
    int address = ui.askAddress();
    int value = ui.askValue();
    memory.setCell(address, static_cast<uint8_t>(value));
    ui.displayState(memory, cpu, screen);
}

void VoleSimulator::runAtOnce() {
    while (!cpu.isHalted()) {
        cpu.step(memory, screen);
    }
    ui.displayState(memory, cpu, screen);
}

void VoleSimulator::runStepByStep() {
    while (!cpu.isHalted()) {
        ui.displayState(memory, cpu, screen);
        ui.waitForEnter();
        cpu.step(memory, screen);
    }
    ui.displayState(memory, cpu, screen);
}