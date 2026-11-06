#include "Memory.h"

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