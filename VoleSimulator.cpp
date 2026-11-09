#include "VoleSimulator.h"
#include <vector>

// ==========================================
// GUI METHODS (Used by MainWindow buttons)
// ==========================================

bool VoleSimulator::loadProgramFromFile(const std::string& filename, int startAddress) {
    // 1. Validate address (Even and < FF)
    if (startAddress < 0 || startAddress >= 0xFF || (startAddress % 2 != 0)) {
        return false;
    }

    // 2. Use FileParser to read the file
    std::vector<uint8_t> programBytes;
    if (!parser.parseFile(filename, programBytes)) {
        return false; // File error or invalid hex
    }

    // 3. Load into memory (Memory class checks for invalid opcodes)
    if (!memory.loadProgram(programBytes, startAddress)) {
        return false;
    }

    // 4. Reset CPU and Screen for the new program
    cpu.reset(startAddress);
    screen.clear();

    return true;
}

void VoleSimulator::executeOneStep() {
    if (!cpu.isHalted()) {
        cpu.step(memory, screen);
    }
}

void VoleSimulator::runAll() {
    while (!cpu.isHalted()) {
        cpu.step(memory, screen);
    }
}

void VoleSimulator::resetMachine() {
    cpu.reset(0);
    memory.clear();
    screen.clear();
}

// ==========================================
// CONSOLE METHODS (Used for Part 2 / Text Mode)
// ==========================================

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

    // Use the new method we wrote above!
    if (loadProgramFromFile(fileName, address)) {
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
    ui.displayState(memory, cpu, screen);
    while (!cpu.isHalted()) {
        ui.waitForEnter();
        cpu.step(memory, screen);
        ui.displayState(memory, cpu, screen);
    }
    ui.showMessage("Program had HALTED!");
}