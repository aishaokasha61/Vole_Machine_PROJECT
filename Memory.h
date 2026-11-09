#pragma once
#include <cstdint>
#include <vector>

class Screen; // Forward declaration

class Memory {
private:
    uint8_t cells[256];
    Screen* screenPtr; // Pointer to the Screen

public:
    Memory();
    void setScreen(Screen* s); // <--- THIS MUST BE HERE

    uint8_t readCell(uint8_t address) const;
    void writeCell(uint8_t address, uint8_t value);
    void setCell(uint8_t address, uint8_t value);

    void clear();
    const uint8_t* getCells() const;

    bool loadProgram(const std::vector<uint8_t>& programBytes, int startAddress);
    void dump() const;
};