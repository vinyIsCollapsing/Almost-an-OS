#pragma once
#include "hw/Memory.hpp"
#include "hw/CPU.hpp"
#include "os/MemoryManager.hpp"
#include "os/ProcessManager.hpp"
#include "os/InterruptHandler.hpp"
#include "os/SysCallHandler.hpp"
#include "os/Scheduler.hpp"
#include "devices/ConsoleDevice.hpp"

class System {
public:
    Memory            mem;
    InterruptHandler  ih;
    ConsoleDevice     console;
    SysCallHandler    sc;
    CPU               cpu;
    MemoryManager     mm;
    ProcessManager    pm;
    Scheduler         sched;

    System(int memSize = 1024, int tamPg = 8)
        : mem(memSize),
          console(mem),
          sc(mem, console),
          cpu(mem, ih, sc, tamPg),
          mm(mem, tamPg),
          pm(mm),
          sched(pm, cpu, console) {
            console.start();
            sched.start();
          }

    ~System(){
      sched.stop();
      console.stop();
    }
};