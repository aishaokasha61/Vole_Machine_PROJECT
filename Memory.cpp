#include "Memory.h"
#include "FileParser.h"
#include "HexUtils.h"
#include <iostream>
#include <vector>
void Memory::clear() {
    for (int i = 0; i < 256; i++) {
        cells[i] = 0;
    }
}

Memory::Memory() {
    clear();
}

uint8_t Memory::getCell(int address) const {
    if (address >= 0 && address < 256) {
        return cells[address];
    }
    return 0;
}

void Memory::setCell(int address, uint8_t value) {
    if (address >= 0 && address < 256) {
        cells[address] = value;
    }
}
bool Memory::loadProgram(const std::string& fileName, int startAddress) {
    if (startAddress < 0 || startAddress > 255) {
        return false;
    }

    std::vector<uint8_t> programBytes;
    if (!FileParser::parseFile(fileName, programBytes)) {
        return false;
    }

    if (startAddress + programBytes.size() > 256) {
        return false;
    }

    for (size_t index = 0; index < programBytes.size(); index++) {
        cells[startAddress + index] = programBytes[index];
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