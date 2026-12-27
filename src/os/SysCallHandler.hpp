#pragma once
#include <iostream>
#include "../hw/Memory.hpp"
#include "../hw/CPUContext.hpp"

struct SysCallResult {
    bool blocking = false;   // T2B: true if IN/OUT blocks
};

class SysCallHandler {
    Memory& mem;
public:
    explicit SysCallHandler(Memory& m) : mem(m) {}

    SysCallResult handle(CPUContext& ctx,
                         const std::vector<int>& pages, int tamPg) {
        int op    = ctx.reg[8];
        int param = ctx.reg[9];

        auto translate = [&](int logical) -> int {
            int pageNum = logical / tamPg;
            int offset  = logical % tamPg;
            if (logical < 0 || pageNum < 0 ||
                pageNum >= static_cast<int>(pages.size())) return -1;
            return pages[pageNum] * tamPg + offset;
        };

        if (op == 1) {  // IN
            int addr = translate(param);
            if (addr < 0) return {false};
            int v;
            std::cout << "[IN] value: ";
            std::cin >> v;
            mem.m[addr].p = v;
            return {false};
        }
        if (op == 2) {  // OUT
            int addr = translate(param);
            if (addr < 0) return {false};
            std::cout << "[OUT] " << mem.m[addr].p << "\n";
            return {false};
        }
        return {false};
    }
};