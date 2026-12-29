#pragma once
#include <vector>
#include "../hw/Word.hpp"

// Faithful translation of Software/Programs/Programs.java
// Standardized English names (semantics of the instructions preserved).
//
// NOTE: some programs in the original Java relied on the (buggy)
// always-true legality check to write to positions beyond their
// allocated pages. With correct page translation those writes
// raise intEnderecoInvalido. Each program below either pads its
// tail with DATA or relocates its far positions so that every
// accessed address falls inside its allocated pages.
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

// Padded to cover positions 10-14 (written by STD). Now 15 words = 2 pages.
inline const std::vector<Word> minimal = {
    Word{Opcode::LDI, 0, -1, 999},  // 0
    Word{Opcode::STD, 0, -1, 10},   // 1
    Word{Opcode::STD, 0, -1, 11},   // 2
    Word{Opcode::STD, 0, -1, 12},   // 3
    Word{Opcode::STD, 0, -1, 13},   // 4
    Word{Opcode::STD, 0, -1, 14},   // 5
    Word{Opcode::STOP},             // 6
    Word{Opcode::DATA},             // 7
    Word{Opcode::DATA},             // 8
    Word{Opcode::DATA},             // 9
    Word{Opcode::DATA},             // 10
    Word{Opcode::DATA},             // 11
    Word{Opcode::DATA},             // 12
    Word{Opcode::DATA},             // 13
    Word{Opcode::DATA},             // 14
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

// Relocated: original used position 50; now uses 19 (just past the
// program end at 18). Program is 20 words = 3 pages.
inline const std::vector<Word> factorialTrap = {
    Word{Opcode::LDI, 0, -1, 7},      // 0
    Word{Opcode::STD, 0, -1, 19},     // 1  (was 50)
    Word{Opcode::LDD, 0, -1, 19},     // 2  (was 50)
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
    Word{Opcode::DATA},               // 19  (new, replaces 50)
};

// Relocated: original used position 100; now uses 56 (just past the
// program end at 55). Program is 57 words = 8 pages.
inline const std::vector<Word> fibonacciTrap = {
    Word{Opcode::LDI, 8, -1, 1},        // 0  IN
    Word{Opcode::LDI, 9, -1, 56},       // 1 (was 100)
    Word{Opcode::TRAP},                 // 2
    Word{Opcode::LDD, 7, -1, 56},       // 3 (was 100)
    Word{Opcode::LDI, 3, -1, 0},        // 4
    Word{Opcode::ADD, 3, 7, -1},        // 5
    Word{Opcode::LDI, 4, -1, 36},       // 6
    Word{Opcode::LDI, 1, -1, -1},       // 7
    Word{Opcode::STD, 1, -1, 41},       // 8
    Word{Opcode::JMPIL, 4, 7, -1},      // 9
    Word{Opcode::JMPIE, 4, 7, -1},      // 10
    Word{Opcode::ADDI, 7, -1, 41},      // 11
    Word{Opcode::LDI, 1, -1, 0},        // 12
    Word{Opcode::STD, 1, -1, 41},       // 13
    Word{Opcode::SUBI, 3, -1, 1},       // 14
    Word{Opcode::JMPIE, 4, 3, -1},      // 15
    Word{Opcode::ADDI, 3, -1, 1},       // 16
    Word{Opcode::LDI, 2, -1, 1},        // 17
    Word{Opcode::STD, 2, -1, 42},       // 18
    Word{Opcode::SUBI, 3, -1, 2},       // 19
    Word{Opcode::JMPIE, 4, 3, -1},      // 20
    Word{Opcode::LDI, 0, -1, 43},       // 21
    Word{Opcode::LDI, 6, -1, 25},       // 22
    Word{Opcode::LDI, 5, -1, 0},        // 23
    Word{Opcode::ADD, 5, 7, -1},        // 24
    Word{Opcode::LDI, 7, -1, 0},        // 25
    Word{Opcode::ADD, 7, 5, -1},        // 26
    Word{Opcode::LDI, 3, -1, 0},        // 27
    Word{Opcode::ADD, 3, 1, -1},        // 28
    Word{Opcode::LDI, 1, -1, 0},        // 29
    Word{Opcode::ADD, 1, 2, -1},        // 30
    Word{Opcode::ADD, 2, 3, -1},        // 31
    Word{Opcode::STX, 0, 2, -1},        // 32
    Word{Opcode::ADDI, 0, -1, 1},       // 33
    Word{Opcode::SUB, 7, 0, -1},        // 34
    Word{Opcode::JMPIG, 6, 7, -1},      // 35
    Word{Opcode::STOP},                 // 36
    Word{Opcode::DATA}, Word{Opcode::DATA}, Word{Opcode::DATA}, Word{Opcode::DATA}, // 37-40
    Word{Opcode::DATA}, Word{Opcode::DATA}, Word{Opcode::DATA}, Word{Opcode::DATA}, // 41-44
    Word{Opcode::DATA}, Word{Opcode::DATA}, Word{Opcode::DATA}, Word{Opcode::DATA}, // 45-48
    Word{Opcode::DATA}, Word{Opcode::DATA}, Word{Opcode::DATA}, Word{Opcode::DATA}, // 49-52
    Word{Opcode::DATA}, Word{Opcode::DATA}, Word{Opcode::DATA},                     // 53-55
    Word{Opcode::DATA},               // 56  (new, replaces 100)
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

// Relocated: original used positions 96-99 for jump targets; now 51-54.
// Position 51 was unused DATA, 52/53 were unused DATA, 54 is new.
// Program is 55 words = 7 pages (same as before).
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
    Word{Opcode::STD, 3, -1, 54},     // 15  (was 99)
    Word{Opcode::LDI, 3, -1, 22},     // 16
    Word{Opcode::STD, 3, -1, 53},     // 17  (was 98)
    Word{Opcode::LDI, 3, -1, 38},     // 18
    Word{Opcode::STD, 3, -1, 52},     // 19  (was 97)
    Word{Opcode::LDI, 3, -1, 25},     // 20
    Word{Opcode::STD, 3, -1, 51},     // 21  (was 96)
    Word{Opcode::LDI, 6, -1, 0},      // 22
    Word{Opcode::ADD, 6, 7, -1},      // 23
    Word{Opcode::SUBI, 6, -1, 1},     // 24
    Word{Opcode::JMPIEM, -1, 6, 52},  // 25  (was 97)
    Word{Opcode::LDX, 0, 5, -1},      // 26
    Word{Opcode::LDX, 1, 4, -1},      // 27
    Word{Opcode::LDI, 2, -1, 0},      // 28
    Word{Opcode::ADD, 2, 0, -1},      // 29
    Word{Opcode::SUB, 2, 1, -1},      // 30
    Word{Opcode::ADDI, 4, -1, 1},     // 31
    Word{Opcode::SUBI, 6, -1, 1},     // 32
    Word{Opcode::JMPILM, -1, 2, 54},  // 33  (was 99)
    Word{Opcode::STX, 5, 1, -1},      // 34
    Word{Opcode::SUBI, 4, -1, 1},     // 35
    Word{Opcode::STX, 4, 0, -1},      // 36
    Word{Opcode::ADDI, 4, -1, 1},     // 37
    Word{Opcode::JMPIGM, -1, 6, 54},  // 38
    Word{Opcode::ADDI, 5, -1, 1},     // 39
    Word{Opcode::SUBI, 7, -1, 1},     // 40
    Word{Opcode::LDI, 4, -1, 0},      // 41
    Word{Opcode::ADD, 4, 5, -1},      // 42
    Word{Opcode::ADDI, 4, -1, 1},     // 43
    Word{Opcode::JMPIGM, -1, 7, 53},  // 44
    Word{Opcode::STOP},               // 45
    Word{Opcode::DATA}, Word{Opcode::DATA}, Word{Opcode::DATA}, Word{Opcode::DATA}, // 46-49
    Word{Opcode::DATA}, Word{Opcode::DATA}, Word{Opcode::DATA}, Word{Opcode::DATA}, // 50-53
    Word{Opcode::DATA},               // 54  (new, replaces 99)
};

}  // namespace Programs