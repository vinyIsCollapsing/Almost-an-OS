#pragma once
#include <vector>
#include <iostream>
#include "Word.hpp"

class Memory {
public:
    int tamMem;
    std::vector<Word> m;

    explicit Memory(int size) : tamMem(size), m(size) {}

    void dump(int idx) const {
        const Word& w = m[idx];
        std::cout << "[ " << opcodeName(w.opc) << ", "
                  << w.r1 << ", " << w.r2 << ", " << w.p << " ]\n";
    }

    void dump(int ini, int fim) const {
        if (ini < 0) ini = 0;
        if (fim > tamMem) fim = tamMem;
        for (int i = ini; i < fim; ++i) {
            std::cout << i << ": ";
            dump(i);
        }
    }
};