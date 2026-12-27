#pragma once

enum class Opcode {
    UNUSED, DATA,
    JMP, JMPI, JMPIG, JMPIL, JMPIE,
    JMPIM, JMPIGM, JMPILM, JMPIEM, STOP,
    JMPIGK, JMPILK, JMPIEK, JMPIGT,
    ADDI, SUBI, ADD, SUB, MULT,
    LDI, LDD, STD, LDX, STX, MOVE,
    TRAP
};

enum class Interrupts {
    noInterrupt,
    intInvalidAddress,
    intInvalidInstruction,
    intOverflow,
    intSTOP,
    intTimer,   // T2A
    intIO       // T2B
};

inline const char* opcodeName(Opcode o) {
    switch (o) {
        case Opcode::UNUSED: return "___";
        case Opcode::DATA:   return "DATA";
        case Opcode::JMP:    return "JMP";
        case Opcode::JMPI:   return "JMPI";
        case Opcode::JMPIG:  return "JMPIG";
        case Opcode::JMPIL:  return "JMPIL";
        case Opcode::JMPIE:  return "JMPIE";
        case Opcode::JMPIM:  return "JMPIM";
        case Opcode::JMPIGM: return "JMPIGM";
        case Opcode::JMPILM: return "JMPILM";
        case Opcode::JMPIEM: return "JMPIEM";
        case Opcode::STOP:   return "STOP";
        case Opcode::JMPIGK: return "JMPIGK";
        case Opcode::JMPILK: return "JMPILK";
        case Opcode::JMPIEK: return "JMPIEK";
        case Opcode::JMPIGT: return "JMPIGT";
        case Opcode::ADDI:   return "ADDI";
        case Opcode::SUBI:   return "SUBI";
        case Opcode::ADD:    return "ADD";
        case Opcode::SUB:    return "SUB";
        case Opcode::MULT:   return "MULT";
        case Opcode::LDI:    return "LDI";
        case Opcode::LDD:    return "LDD";
        case Opcode::STD:    return "STD";
        case Opcode::LDX:    return "LDX";
        case Opcode::STX:    return "STX";
        case Opcode::MOVE:   return "MOVE";
        case Opcode::TRAP:   return "TRAP";
    }
    return "?";
}