#include "Memory.h"
#include "Screen.h"
#include "Instruction.h"
#include "HexUtils.h"
#include <iostream>

Memory::Memory() : screenPtr(nullptr) {
    clear();
}

void Memory::setScreen(Screen* s) {
    screenPtr = s; // so memory can connect to screen
}

uint8_t Memory::readCell(uint8_t address) const {
    if (address < 256) {
        return cells[address];
    }
    return 0;
}

void Memory::writeCell(uint8_t address, uint8_t value) {
    if (address < 256) {
        if (address == 0xFF) {
            if (screenPtr) {
                screenPtr->write(value); // Send to screen, DO NOT store in cells
            }
        } else {
            cells[address] = value;
        }
    }
}

void Memory::setCell(uint8_t address, uint8_t value) {
    writeCell(address, value);
}

void Memory::clear() {
    for (int i = 0; i < 256; i++) {
        cells[i] = 0;
    }
}

const uint8_t* Memory::getCells() const {
    return cells;
}

bool Memory::loadProgram(const std::vector<uint8_t>& programBytes, int startAddress) {
    if (startAddress < 0 || startAddress >= 0xFF || (startAddress % 2 != 0)) {
        return false;
    }
    if (startAddress + programBytes.size() > 256) {
        return false;
    }
    for (size_t i = 0; i + 1 < programBytes.size(); i += 2) { // bec. each instruction is 16_bits == 2 bytes
        uint16_t instructionCode = (static_cast<uint16_t>(programBytes[i]) << 8) | programBytes[i + 1];
        Instruction tempInst(instructionCode);
        if (!tempInst.isValid()) {
            return false;
        }
    }
    for (size_t i = 0; i < programBytes.size(); ++i) {
        cells[startAddress + i] = programBytes[i];
    }
    return true;
}

void Memory::dump() const {
    for (int rowNumber = 0; rowNumber < 16; rowNumber++) {
        std::cout << HexUtils::byteToHex(rowNumber * 16) << ": ";
        for (int columnNumber = 0; columnNumber < 16; columnNumber++) {
            std::cout << HexUtils::byteToHex(cells[rowNumber * 16 + columnNumber]) << " ";
        }
        std::cout << "\n";
    }
}