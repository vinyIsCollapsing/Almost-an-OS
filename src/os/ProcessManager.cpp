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
    ready.push_back(pcb);       // Novo processo criado está pronto
    return pcb;
}

void ProcessManager::finish(int id) {
    for (auto it = processes.begin(); it != processes.end(); ++it) {
        if ((*it)->id == id) {
            removeFromReady(id);
            if(running && running->id == id) running = nullptr;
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

void ProcessManager::addToReady(std::shared_ptr<PCB> pcb){
    ready.push_back(std::move(pcb));
}

bool ProcessManager::removeFromReady(int id){
    for(auto it = ready.begin(); it != ready.end(); ++it){
        if((*it)->id == id){
            ready.erase(it);
            return true;
        }
    }
    return false;
}