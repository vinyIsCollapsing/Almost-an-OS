#pragma once
#include <vector>
#include "../hw/Memory.hpp"

class MemoryManager {
public:
    int tamMem, tamPg, numFrames;
    std::vector<bool> freeFrames;  // true = free
    Memory& mem;

    MemoryManager(Memory& m, int tamPg = 8)
        : tamMem(m.tamMem), tamPg(tamPg),
          numFrames(m.tamMem / tamPg),
          freeFrames(numFrames, true), mem(m) {}

    bool canAllocate(int words) const {
        int need = (words + tamPg - 1) / tamPg;
        int free = 0;
        for (bool f : freeFrames) if (f) ++free;
        return need <= free;
    }

    // Returns a list of allocated frames; returns an empty list if the operation fails
    std::vector<int> allocate(int words) {
        int need = (words + tamPg - 1) / tamPg;
        std::vector<int> out;
        out.reserve(need);
        for (int i = 0; i < numFrames && (int)out.size() < need; ++i) {
            if (freeFrames[i]) {
                freeFrames[i] = false;
                out.push_back(i);
            }
        }
        if ((int)out.size() < need) {
            for (int f : out) freeFrames[f] = true;
            return {};
        }
        return out;
    }

    void deallocate(const std::vector<int>& pages) {
        for (int f : pages) {
            freeFrames[f] = true;
            for (int i = f * tamPg; i < (f + 1) * tamPg; ++i)
                mem.m[i] = Word{Opcode::UNUSED, -1, -1, -1};
        }
    }
};