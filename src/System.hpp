#pragma once
#include "hw/Memory.hpp"
#include "hw/CPU.hpp"
#include "os/MemoryManager.hpp"
#include "os/ProcessManager.hpp"
#include "os/InterruptHandler.hpp"
#include "os/SysCallHandler.hpp"

class System {
public:
    Memory          mem;
    InterruptHandler ih;
    SysCallHandler  sc;
    CPU             cpu;
    MemoryManager   gm;
    ProcessManager  gp;

    System(int memSize = 1024, int tamPg = 8)
        : mem(memSize),
          sc(mem),
          cpu(mem, ih, sc, tamPg),
          gm(mem, tamPg),
          gp(gm) {}
};