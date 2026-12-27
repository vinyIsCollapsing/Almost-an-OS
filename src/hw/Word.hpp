#pragma once
#include "Opcode.hpp"

// Aggregate: use Word{Opcode::LDI, 0, -1, 4} or Word{Opcode::STOP}
struct Word {
    Opcode opc = Opcode::UNUSED;
    int r1 = -1;
    int r2 = -1;
    int p  = -1;
};