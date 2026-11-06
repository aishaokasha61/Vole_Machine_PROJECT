#pragma once
#include <cstdint>
#include <string>

class Memory {
private:
    uint8_t cells[256];

public:
    Memory();
    void clear();
    uint8_t getCell(int address) const;
    void setCell(int address, uint8_t value);

    bool loadProgram(const std::string& fileName, int startAddress);
    void dump() const;
};