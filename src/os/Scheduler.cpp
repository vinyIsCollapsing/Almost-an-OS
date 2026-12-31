#include <iostream>
#include <limits>
#include <thread>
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

void Scheduler::start() {
    std::cout << "[SCHED] starting cpu thread\n" << std::flush;
    running = true;
    cpuThread = std::thread([this] { cpuLoop(); });
}

void Scheduler::stop() {
    stopRequested = true;
    running = false;
    cv.notify_all();
    if (cpuThread.joinable()) cpuThread.join();
}

void Scheduler::submit(std::shared_ptr<PCB> pcb) {
    {
        std::lock_guard<std::mutex> lk(mtx);
        pm.addToReady(pcb);
    }
    cv.notify_one();
}

void Scheduler::onIODone(int pid) {
    auto pcb = pm.getById(pid);
    if (!pcb) return;
    {
        std::lock_guard<std::mutex> lk(mtx);
        pcb->state = ProcessState::READY;
        pm.addToReady(pcb);
    }
    cv.notify_one();
}

void Scheduler::waitForAll() {
    std::unique_lock<std::mutex> lk(mtx);
    cv.wait(lk, [&] {
        if (!pm.getReady().empty()) return false;
        if (pm.getRunning() != nullptr) return false;
        for (auto& p : pm.getAll()) {
            if (p->state == ProcessState::BLOCKED) return false;
        }
        return true;
    });
}

void Scheduler::cpuLoop() {
    while (true) {
        std::shared_ptr<PCB> pcb;
        {
            std::unique_lock<std::mutex> lk(mtx);
            cv.wait(lk, [&] {
                return stopRequested || !pm.getReady().empty();
            });
            if (stopRequested) break;
            if (pm.getReady().empty()) continue;

            pcb = pm.getReady().front();
            pm.removeFromReady(pcb->id);
            pcb->state = ProcessState::RUNNING;
            pm.setRunning(pcb);
        }

        cpu.loadContext(pcb->context, pcb->pages, pcb->id);

        if (verbose) {
            std::cout << "[SCHED] run id=" << pcb->id
                      << " (" << pcb->progName << ")"
                      << " pc=" << pcb->context.pc << "\n";
        }

        Interrupts result = cpu.run(delta);
        pcb->context = cpu.saveContext();

        {
            std::lock_guard<std::mutex> lk(mtx);
            pm.setRunning(nullptr);

            if (result == Interrupts::intTimer) {
                if (verbose) {
                    std::cout << "[SCHED] id=" << pcb->id
                              << " slice expired pc=" << pcb->context.pc << "\n";
                }
                pcb->state = ProcessState::READY;
                pm.addToReady(pcb);
            } else if (result == Interrupts::intIO) {
                if (verbose) {
                    std::cout << "[SCHED] id=" << pcb->id
                              << " blocked on IO\n";
                }
                pcb->state = ProcessState::BLOCKED;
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
        }

        cv.notify_all();  // wake waitForAll / submit
    }
}