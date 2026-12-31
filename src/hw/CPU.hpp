#pragma once
#include <array>
#include <atomic>
#include <vector>
#include <iostream>
#include "Memory.hpp"
#include "CPUContext.hpp"

class InterruptHandler;
class SysCallHandler;

class CPU {
private:
    static constexpr int MAX_INT = 32767;
    static constexpr int MIN_INT = -32767;

    Memory& mem;
    InterruptHandler& ih;
    SysCallHandler& sc;
    int tamPg;
    std::atomic<bool> debug {false};

    CPUContext ctx;
    const std::vector<int>* pages = nullptr;
    int currentPid = -1;

    bool legal(int physical) const {
        return physical >= 0 && physical < mem.tamMem;
    }

    int translate(int logical) const {
        if (!pages) return -1;
        int pageNum = logical / tamPg;
        int offset  = logical % tamPg;
        if (logical < 0 || pageNum < 0 ||
            pageNum >= static_cast<int>(pages->size())) return -1;
        return (*pages)[pageNum] * tamPg + offset;
    }

    bool testOverflow(int v) {
        if (v < MIN_INT || v > MAX_INT) {
            ctx.irpt = Interrupts::intOverflow;
            return false;
        }
        return true;
    }

public:
    CPU(Memory& m, InterruptHandler& h, SysCallHandler& s,
        int tamPg, bool dbg = false)
        : mem(m), ih(h), sc(s), tamPg(tamPg), debug(dbg) {}

    void setDebug(bool d) { debug.store(d); }

    void loadContext(const CPUContext& c, const std::vector<int>& p, int pid = -1) {
        ctx = c;
        pages = &p;
        currentPid = pid;
    }

    CPUContext saveContext() const { return ctx; }

    // Runs until: delta instructions, STOP, a blocking system call, or an error
    Interrupts run(int delta);
};