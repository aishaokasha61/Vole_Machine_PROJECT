#pragma once
#include <cstdint>
#include <string>

class Instruction {
private:
    uint16_t code;

public:
    Instruction(uint16_t instructionCode = 0);
    bool isValid() const;
    uint8_t getOpcode() const;
    uint8_t getR() const;
    uint8_t getX() const;
    uint8_t getY() const;
    uint8_t getXY() const;
    std::string toString() const;
};
