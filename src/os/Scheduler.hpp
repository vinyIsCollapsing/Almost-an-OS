#pragma once
#include "ProcessManager.hpp"
#include "../hw/CPU.hpp"

class Scheduler{
    ProcessManager& pm;
    CPU& cpu;
    int delta = 10;         // Instructions per time slice
    bool verbose = true;

public:
    Scheduler(ProcessManager& pm, CPU& c) : pm(pm), cpu(c) {}

    void    setDelta(int d)     { delta = d; }
    int     getDelta() const    { return delta; }
    void    setVerbose(bool v)  { verbose = v; }
    bool    isVerbose() const   { return verbose; }

    // Round robin
    void execAll();

    // Run a single process to completion (no time slicing)
    Interrupts executeToCompletion(std::shared_ptr<PCB> pcb);
};