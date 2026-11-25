#include "CPU.h"

CPU::CPU() {
    reset(0);
}

void CPU::reset(int startAddress) {
    programCounter = startAddress;
    halted = false;
    for (int index = 0; index < 16; index++) {
        registers[index] = 0;
    }
    programCounter = static_cast<uint8_t>(startAddress);
    instructionRegister = Instruction(0);
    halted = false;
}

void CPU::fetch(const Memory& memory) {
    int firstByte = memory.readCell(programCounter);
    int secondByte = memory.readCell(programCounter + 1);
    instructionRegister = Instruction(static_cast<uint16_t>((firstByte << 8) | secondByte));
    programCounter = static_cast<uint8_t>(programCounter + 2);
}

bool CPU::step(Memory& memory, Screen& screen) {
    if (halted) {
        return false;
    }

    fetch(memory);

    if (!instructionRegister.isValid()) {
        halted = true;
        return false;
    }

    execute(memory, screen);
    return true;
}

void CPU::execute(Memory& memory, Screen& screen) {
    uint8_t opcode = instructionRegister.getOpcode();
    uint8_t registerIndex = instructionRegister.getR();
    uint8_t firstOperandIndex = instructionRegister.getX();
    uint8_t secondOperandIndex = instructionRegister.getY();
    uint8_t operandByte = instructionRegister.getXY();

    switch (opcode) {
    case 0x1:
        registers[registerIndex] = memory.readCell(operandByte);
        break;
    case 0x2:
        registers[registerIndex] = operandByte;
        break;
    case 0x3:
        if (operandByte == 0xFF) {
            screen.write(registers[registerIndex]);
        } else {
            memory.setCell(operandByte, registers[registerIndex]);
        }
        break;
    case 0x4:
        registers[secondOperandIndex] = registers[firstOperandIndex];
        break;
    case 0x5:
        registers[registerIndex] = static_cast<uint8_t>(registers[firstOperandIndex] + registers[secondOperandIndex]);
        break;
    case 0x6:
        registers[registerIndex] = numberToFloatingPoint(
            floatingPointToNumber(registers[firstOperandIndex]) + floatingPointToNumber(registers[secondOperandIndex]));
        break;
    case 0x7:
        registers[registerIndex] = static_cast<uint8_t>(registers[firstOperandIndex] | registers[secondOperandIndex]);
        break;
    case 0x8:
        registers[registerIndex] = static_cast<uint8_t>(registers[firstOperandIndex] & registers[secondOperandIndex]);
        break;
    case 0x9:
        registers[registerIndex] = static_cast<uint8_t>(registers[firstOperandIndex] ^ registers[secondOperandIndex]);
        break;
    case 0xA: {
        int steps = secondOperandIndex % 8;
        uint8_t value = registers[registerIndex];
        registers[registerIndex] = static_cast<uint8_t>((value >> steps) | (value << (8 - steps)));
        break;
    }
    case 0xB:
        if (registers[registerIndex] == registers[0]) {
            programCounter = operandByte;
        }
        break;
    case 0xC:
        halted = true;
        break;
    }
}

double CPU::floatingPointToNumber(uint8_t pattern) const {
    int exponent = ((pattern >> 4) & 0x7) - 4;
    double number = (pattern & 0xF) / 16.0;
    for (int count = 0; count < exponent; count++) {
        number *= 2;
    }
    for (int count = 0; count > exponent; count--) {
        number /= 2;
    }
    if (pattern & 0x80) {
        number = -number;
    }
    return number;
}

uint8_t CPU::numberToFloatingPoint(double number) const {
    if (number == 0) {
        return 0;
    }

    uint8_t signBit = 0;
    if (number < 0) {
        signBit = 0x80;
        number = -number;
    }

    int exponent = 0;
    while (number >= 1) {
        number /= 2;
        exponent++;
    }
    while (number < 0.5) {
        number *= 2;
        exponent--;
    }

    if (exponent + 4 > 7) {
        return static_cast<uint8_t>(signBit | 0x7F);
    }
    if (exponent + 4 < 0) {
        return 0;
    }

    int mantissa = static_cast<int>(number * 16);
    return static_cast<uint8_t>(signBit | ((exponent + 4) << 4) | mantissa);
}

uint8_t CPU::getRegister(int index) const {
    if (index >= 0 && index < 16) {
        return registers[index];
    }
    return 0;
}

void CPU::setRegister(int index, uint8_t value) {
    if (index >= 0 && index < 16) {
        registers[index] = value;
    }
}

uint8_t CPU::getPC() const {
    return programCounter;
}

void CPU::setPC(int address) {
    programCounter = static_cast<uint8_t>(address);
}

Instruction CPU::getIR() const {
    return instructionRegister;
}

bool CPU::isHalted() const {
    return halted;
}
