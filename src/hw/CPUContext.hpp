#pragma once
#include <array>
#include "Word.hpp"

struct CPUContext {
    int pc = 0;
    Word ir;
    std::array<int, 10> reg{};
    Interrupts irpt = Interrupts::noInterrupt;
    int base = 0;
    int limite = 0;
};