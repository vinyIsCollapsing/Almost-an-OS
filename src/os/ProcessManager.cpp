#include "ProcessManager.hpp"
#include <iostream>

std::shared_ptr<PCB> ProcessManager::create(const std::vector<Word>& program,
                                            const std::string& name) {
    if (!gm.canAllocate(static_cast<int>(program.size()))) {
        std::cout << "No memory for process ID " << nextId << "\n";
        return nullptr;
    }

    auto pages = gm.allocate(static_cast<int>(program.size()));
    if (pages.empty()) return nullptr;

    auto pcb = std::make_shared<PCB>();
    pcb->id       = nextId++;
    pcb->progName = name;
    pcb->pages    = pages;
    pcb->state    = ProcessState::READY;
    pcb->context  = CPUContext{};  // pc=0, regs=0, irpt=noInterrupt

    // Copia o programa para os frames alocados (página a página)
    for (size_t i = 0; i < program.size(); ++i) {
        int pageNum  = static_cast<int>(i) / gm.tamPg;
        int offset   = static_cast<int>(i) % gm.tamPg;
        int physical = pages[pageNum] * gm.tamPg + offset;
        gm.mem.m[physical] = program[i];
    }

    processes.push_back(pcb);
    return pcb;
}

void ProcessManager::finish(int id) {
    for (auto it = processes.begin(); it != processes.end(); ++it) {
        if ((*it)->id == id) {
            gm.deallocate((*it)->pages);
            processes.erase(it);
            return;
        }
    }
}

std::shared_ptr<PCB> ProcessManager::getById(int id) {
    for (auto& p : processes) {
        if (p->id == id) return p;
    }
    return nullptr;
}