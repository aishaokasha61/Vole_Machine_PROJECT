#include "Instruction.h"
#include "HexUtils.h"

Instruction::Instruction(uint16_t instructionCode) {
    code = instructionCode;
}

bool Instruction::isValid() const {
    uint8_t opcode = getOpcode();
    return opcode >= 1 && opcode <= 12;
}

uint8_t Instruction::getOpcode() const {
    return static_cast<uint8_t>(code >> 12);
}

uint8_t Instruction::getR() const {
    return static_cast<uint8_t>((code >> 8) & 0xF);
}

uint8_t Instruction::getX() const {
    return static_cast<uint8_t>((code >> 4) & 0xF);
}

uint8_t Instruction::getY() const {
    return static_cast<uint8_t>(code & 0xF);
}

uint8_t Instruction::getXY() const {
    return static_cast<uint8_t>(code & 0xFF);
}

std::string Instruction::toString() const {
    return HexUtils::byteToHex(static_cast<uint8_t>(code >> 8)) +
           HexUtils::byteToHex(static_cast<uint8_t>(code & 0xFF));
}
