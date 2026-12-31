#pragma once
#include <iostream>
#include "../hw/Memory.hpp"
#include "../hw/CPUContext.hpp"
#include "../devices/ConsoleDevice.hpp"

struct SysCallResult {
    bool blocking = false;   // T2B: true if IN/OUT blocks
};

class SysCallHandler {
    Memory& mem;
    ConsoleDevice& console;

public:
    explicit SysCallHandler(Memory& m, ConsoleDevice& c) : mem(m), console(c) {}

    SysCallResult handle(CPUContext& ctx,
                         const std::vector<int>& pages, int tamPg, int currentPid) {
        int op    = ctx.reg[8];
        int param = ctx.reg[9];

        auto translate = [&](int logical) -> int {
            int pageNum = logical / tamPg;
            int offset  = logical % tamPg;
            if (logical < 0 || pageNum < 0 ||
                pageNum >= static_cast<int>(pages.size())) return -1;
            return pages[pageNum] * tamPg + offset;
        };

        if (op == 1 || op == 2) {
            int phys = translate(param);
            if (phys < 0) return {false};
            IORequest req{currentPid, op, phys};
            console.submit(req);
            return {true};
        }
        return {false};
    }
};