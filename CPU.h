#pragma once
#include <cstdint>
#include "Instruction.h"
#include "Memory.h"
#include "Screen.h"

class CPU {
private:
    uint8_t registers[16];
    uint8_t programCounter;
    Instruction instructionRegister;
    bool halted;

    void execute(Memory& memory, Screen& screen);
    double floatingPointToNumber(uint8_t pattern) const;
    uint8_t numberToFloatingPoint(double number) const;

public:
    CPU();
    void fetch(const Memory& memory);
    bool step(Memory& memory, Screen& screen);
    uint8_t getRegister(int index) const;
    void setRegister(int index, uint8_t value);
    uint8_t getPC() const;
    void setPC(int address);
    Instruction getIR() const;
    bool isHalted() const;
    void reset(int startAddress);
};
