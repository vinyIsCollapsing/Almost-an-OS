#include <iostream>
#include <limits>
#include "Scheduler.hpp"
#include "../hw/Opcode.hpp"

static const char* interruptName(Interrupts i){
    switch(i){
        case Interrupts::noInterrupt:           return "noInterrupt";
        case Interrupts::intInvalidAddress:     return "intInvalidAddress";
        case Interrupts::intInvalidInstruction: return "intInvalidInstruction";
        case Interrupts::intOverflow:           return "intOverflow";
        case Interrupts::intSTOP:               return "intSTOP";
        case Interrupts::intTimer:              return "intTimer";
        case Interrupts::intIO:                 return "intIO";
    }
    return "?";
}

Interrupts Scheduler::executeToCompletion(std::shared_ptr<PCB> pcb) {
    pm.removeFromReady(pcb->id);
    pcb->state = ProcessState::RUNNING;
    pm.setRunning(pcb);

    cpu.loadContext(pcb->context, pcb->pages);
    Interrupts result = cpu.run(std::numeric_limits<int>::max());
    pcb->context = cpu.saveContext();
    pm.setRunning(nullptr);

    if (result == Interrupts::intSTOP) {
        pm.finish(pcb->id);   // STOP deallocates
    } else {
        pm.finish(pcb->id);   // abort also deallocates
    }
    return result;
}

void Scheduler::execAll() {
    if (verbose) {
        std::cout << "=== execAll (delta=" << delta << " instructions) ===\n";
        std::cout << "Note: programs using TRAP IN will block on stdin.\n";
        std::cout << "Use 'trace on' to inspect individual instructions.\n";
    }

    int slices = 0;
    const int SAFETY_LIMIT = 100000;

    while (!pm.getReady().empty()) {
        auto pcb = pm.getReady().front();
        pm.removeFromReady(pcb->id);
        pcb->state = ProcessState::RUNNING;
        pm.setRunning(pcb);

        if (verbose) {
            std::cout << "[SCHED] run  id=" << pcb->id
                      << " (" << pcb->progName << ") pc=" << pcb->context.pc
                      << "\n";
        }

        cpu.loadContext(pcb->context, pcb->pages);
        Interrupts result = cpu.run(delta);
        pcb->context = cpu.saveContext();
        pm.setRunning(nullptr);

        if (result == Interrupts::intTimer) {
            if (verbose) {
                std::cout << "[SCHED] id=" << pcb->id
                          << " slice expired (pc=" << pcb->context.pc << ")\n";
            }
            pcb->state = ProcessState::READY;
            pm.addToReady(pcb);
        } else if (result == Interrupts::intSTOP) {
            if (verbose) {
                std::cout << "[SCHED] id=" << pcb->id << " finished (STOP)\n";
            }
            pm.finish(pcb->id);
        } else {
            if (verbose) {
                std::cout << "[SCHED] id=" << pcb->id << " aborted: "
                          << interruptName(result) << "\n";
            }
            pm.finish(pcb->id);
        }

        if (++slices > SAFETY_LIMIT) {
            if (verbose) std::cout << "[SCHED] safety limit reached\n";
            break;
        }
    }

    if (verbose) {
        std::cout << "=== execAll done (" << slices << " slices) ===\n";
    }
}