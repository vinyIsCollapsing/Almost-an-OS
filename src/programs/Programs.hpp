#pragma once
#include <vector>
#include "../hw/Word.hpp"


namespace Programs {

inline const std::vector<Word> factorial = {
    Word{Opcode::LDI, 0, -1, 4},      // 0
    Word{Opcode::LDI, 1, -1, 1},      // 1
    Word{Opcode::LDI, 6, -1, 1},      // 2
    Word{Opcode::LDI, 7, -1, 8},      // 3
    Word{Opcode::JMPIE, 7, 0, 0},     // 4
    Word{Opcode::MULT, 1, 0, -1},     // 5
    Word{Opcode::SUB, 0, 6, -1},      // 6
    Word{Opcode::JMP, -1, -1, 4},     // 7
    Word{Opcode::STD, 1, -1, 10},     // 8
    Word{Opcode::STOP},               // 9
    Word{Opcode::DATA},               // 10
};

inline const std::vector<Word> minimal = {
    Word{Opcode::LDI, 0, -1, 999},
    Word{Opcode::STD, 0, -1, 10},
    Word{Opcode::STD, 0, -1, 11},
    Word{Opcode::STD, 0, -1, 12},
    Word{Opcode::STD, 0, -1, 13},
    Word{Opcode::STD, 0, -1, 14},
    Word{Opcode::STOP},
};

inline const std::vector<Word> fibonacci10 = {
    Word{Opcode::LDI, 1, -1, 0},      // 0
    Word{Opcode::STD, 1, -1, 20},     // 1
    Word{Opcode::LDI, 2, -1, 1},      // 2
    Word{Opcode::STD, 2, -1, 21},     // 3
    Word{Opcode::LDI, 0, -1, 22},     // 4
    Word{Opcode::LDI, 6, -1, 6},      // 5
    Word{Opcode::LDI, 7, -1, 31},     // 6
    Word{Opcode::LDI, 3, -1, 0},      // 7
    Word{Opcode::ADD, 3, 1, -1},      // 8
    Word{Opcode::LDI, 1, -1, 0},      // 9
    Word{Opcode::ADD, 1, 2, -1},      // 10
    Word{Opcode::ADD, 2, 3, -1},      // 11
    Word{Opcode::STX, 0, 2, -1},      // 12
    Word{Opcode::ADDI, 0, -1, 1},     // 13
    Word{Opcode::SUB, 7, 0, -1},      // 14
    Word{Opcode::JMPIG, 6, 7, -1},    // 15
    Word{Opcode::STOP},               // 16
    Word{Opcode::DATA}, Word{Opcode::DATA}, Word{Opcode::DATA}, // 17-19
    Word{Opcode::DATA}, Word{Opcode::DATA}, Word{Opcode::DATA}, // 20-22
    Word{Opcode::DATA}, Word{Opcode::DATA}, Word{Opcode::DATA}, // 23-25
    Word{Opcode::DATA}, Word{Opcode::DATA}, Word{Opcode::DATA}, // 26-28
    Word{Opcode::DATA},                                          // 29
};

inline const std::vector<Word> factorialTrap = {
    Word{Opcode::LDI, 0, -1, 7},      // 0
    Word{Opcode::STD, 0, -1, 50},     // 1
    Word{Opcode::LDD, 0, -1, 50},     // 2
    Word{Opcode::LDI, 1, -1, -1},     // 3
    Word{Opcode::LDI, 2, -1, 13},     // 4
    Word{Opcode::JMPIL, 2, 0, -1},    // 5
    Word{Opcode::LDI, 1, -1, 1},      // 6
    Word{Opcode::LDI, 6, -1, 1},      // 7
    Word{Opcode::LDI, 7, -1, 13},     // 8
    Word{Opcode::JMPIE, 7, 0, 0},     // 9
    Word{Opcode::MULT, 1, 0, -1},     // 10
    Word{Opcode::SUB, 0, 6, -1},      // 11
    Word{Opcode::JMP, -1, -1, 9},     // 12
    Word{Opcode::STD, 1, -1, 18},     // 13
    Word{Opcode::LDI, 8, -1, 2},      // 14  OUT
    Word{Opcode::LDI, 9, -1, 18},     // 15  addr
    Word{Opcode::TRAP},               // 16
    Word{Opcode::STOP},               // 17
    Word{Opcode::DATA},               // 18
};

inline const std::vector<Word> fibonacciTrap = {
    Word{Opcode::LDI, 8, -1, 1},      // 0  IN
    Word{Opcode::LDI, 9, -1, 100},    // 1
    Word{Opcode::TRAP},               // 2
    Word{Opcode::LDD, 7, -1, 100},    // 3
    Word{Opcode::LDI, 3, -1, 0},      // 4
    Word{Opcode::ADD, 3, 7, -1},      // 5
    Word{Opcode::LDI, 4, -1, 36},     // 6
    Word{Opcode::LDI, 1, -1, -1},     // 7
    Word{Opcode::STD, 1, -1, 41},     // 8
    Word{Opcode::JMPIL, 4, 7, -1},    // 9
    Word{Opcode::JMPIE, 4, 7, -1},    // 10
    Word{Opcode::ADDI, 7, -1, 41},    // 11
    Word{Opcode::LDI, 1, -1, 0},      // 12
    Word{Opcode::STD, 1, -1, 41},     // 13
    Word{Opcode::SUBI, 3, -1, 1},     // 14
    Word{Opcode::JMPIE, 4, 3, -1},    // 15
    Word{Opcode::ADDI, 3, -1, 1},     // 16
    Word{Opcode::LDI, 2, -1, 1},      // 17
    Word{Opcode::STD, 2, -1, 42},     // 18
    Word{Opcode::SUBI, 3, -1, 2},     // 19
    Word{Opcode::JMPIE, 4, 3, -1},    // 20
    Word{Opcode::LDI, 0, -1, 43},     // 21
    Word{Opcode::LDI, 6, -1, 25},     // 22
    Word{Opcode::LDI, 5, -1, 0},      // 23
    Word{Opcode::ADD, 5, 7, -1},      // 24
    Word{Opcode::LDI, 7, -1, 0},      // 25
    Word{Opcode::ADD, 7, 5, -1},      // 26
    Word{Opcode::LDI, 3, -1, 0},      // 27
    Word{Opcode::ADD, 3, 1, -1},      // 28
    Word{Opcode::LDI, 1, -1, 0},      // 29
    Word{Opcode::ADD, 1, 2, -1},      // 30
    Word{Opcode::ADD, 2, 3, -1},      // 31
    Word{Opcode::STX, 0, 2, -1},      // 32
    Word{Opcode::ADDI, 0, -1, 1},     // 33
    Word{Opcode::SUB, 7, 0, -1},      // 34
    Word{Opcode::JMPIG, 6, 7, -1},    // 35
    Word{Opcode::STOP},               // 36
    Word{Opcode::DATA}, Word{Opcode::DATA}, Word{Opcode::DATA}, Word{Opcode::DATA}, // 37-40
    Word{Opcode::DATA}, Word{Opcode::DATA}, Word{Opcode::DATA}, Word{Opcode::DATA}, // 41-44
    Word{Opcode::DATA}, Word{Opcode::DATA}, Word{Opcode::DATA}, Word{Opcode::DATA}, // 45-48
    Word{Opcode::DATA}, Word{Opcode::DATA}, Word{Opcode::DATA}, Word{Opcode::DATA}, // 49-52
    Word{Opcode::DATA}, Word{Opcode::DATA}, Word{Opcode::DATA},                     // 53-55
};

inline const std::vector<Word> factorialSafe = {
    Word{Opcode::LDI, 0, -1, 7},      // 0
    Word{Opcode::STD, 0, -1, 50},     // 1
    Word{Opcode::LDD, 0, -1, 50},     // 2
    Word{Opcode::LDI, 1, -1, -1},     // 3
    Word{Opcode::LDI, 2, -1, 13},     // 4
    Word{Opcode::JMPIL, 2, 0, -1},    // 5
    Word{Opcode::LDI, 1, -1, 1},      // 6
    Word{Opcode::LDI, 6, -1, 1},      // 7
    Word{Opcode::LDI, 7, -1, 13},     // 8
    Word{Opcode::JMPIE, 7, 0, 0},     // 9
    Word{Opcode::MULT, 1, 0, -1},     // 10
    Word{Opcode::SUB, 0, 6, -1},      // 11
    Word{Opcode::JMP, -1, -1, 9},     // 12
    Word{Opcode::STD, 1, -1, 15},     // 13
    Word{Opcode::STOP},               // 14
    Word{Opcode::DATA},               // 15
};

inline const std::vector<Word> bubbleSort = {
    Word{Opcode::LDI, 7, -1, 5},      // 0
    Word{Opcode::LDI, 6, -1, 5},      // 1
    Word{Opcode::LDI, 5, -1, 46},     // 2
    Word{Opcode::LDI, 4, -1, 47},     // 3
    Word{Opcode::LDI, 0, -1, 4},      // 4
    Word{Opcode::STD, 0, -1, 46},     // 5
    Word{Opcode::LDI, 0, -1, 3},      // 6
    Word{Opcode::STD, 0, -1, 47},     // 7
    Word{Opcode::LDI, 0, -1, 5},      // 8
    Word{Opcode::STD, 0, -1, 48},     // 9
    Word{Opcode::LDI, 0, -1, 1},      // 10
    Word{Opcode::STD, 0, -1, 49},     // 11
    Word{Opcode::LDI, 0, -1, 2},      // 12
    Word{Opcode::STD, 0, -1, 50},     // 13
    Word{Opcode::LDI, 3, -1, 25},     // 14
    Word{Opcode::STD, 3, -1, 99},     // 15
    Word{Opcode::LDI, 3, -1, 22},     // 16
    Word{Opcode::STD, 3, -1, 98},     // 17
    Word{Opcode::LDI, 3, -1, 38},     // 18
    Word{Opcode::STD, 3, -1, 97},     // 19
    Word{Opcode::LDI, 3, -1, 25},     // 20
    Word{Opcode::STD, 3, -1, 96},     // 21
    Word{Opcode::LDI, 6, -1, 0},      // 22
    Word{Opcode::ADD, 6, 7, -1},      // 23
    Word{Opcode::SUBI, 6, -1, 1},     // 24
    Word{Opcode::JMPIEM, -1, 6, 97},  // 25
    Word{Opcode::LDX, 0, 5, -1},      // 26
    Word{Opcode::LDX, 1, 4, -1},      // 27
    Word{Opcode::LDI, 2, -1, 0},      // 28
    Word{Opcode::ADD, 2, 0, -1},      // 29
    Word{Opcode::SUB, 2, 1, -1},      // 30
    Word{Opcode::ADDI, 4, -1, 1},     // 31
    Word{Opcode::SUBI, 6, -1, 1},     // 32
    Word{Opcode::JMPILM, -1, 2, 99},  // 33
    Word{Opcode::STX, 5, 1, -1},      // 34
    Word{Opcode::SUBI, 4, -1, 1},     // 35
    Word{Opcode::STX, 4, 0, -1},      // 36
    Word{Opcode::ADDI, 4, -1, 1},     // 37
    Word{Opcode::JMPIGM, -1, 6, 99},  // 38
    Word{Opcode::ADDI, 5, -1, 1},     // 39
    Word{Opcode::SUBI, 7, -1, 1},     // 40
    Word{Opcode::LDI, 4, -1, 0},      // 41
    Word{Opcode::ADD, 4, 5, -1},      // 42
    Word{Opcode::ADDI, 4, -1, 1},     // 43
    Word{Opcode::JMPIGM, -1, 7, 98},  // 44
    Word{Opcode::STOP},               // 45
    Word{Opcode::DATA}, Word{Opcode::DATA}, Word{Opcode::DATA}, Word{Opcode::DATA}, // 46-49
    Word{Opcode::DATA}, Word{Opcode::DATA}, Word{Opcode::DATA}, Word{Opcode::DATA}, // 50-53
};

}  // namespace Programs