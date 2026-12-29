#pragma once
#include <list>
#include <memory>
#include <string>
#include <vector>
#include "PCB.hpp"
#include "MemoryManager.hpp"

class ProcessManager {
    MemoryManager& gm;
    std::vector<std::shared_ptr<PCB>> processes;    // Master list (creation order)
    std::list<std::shared_ptr<PCB>> ready;          // Ready queue (FIFO)
    std::shared_ptr<PCB> running;                   // currently running
    int nextId = 0;

public:
    explicit ProcessManager(MemoryManager& m) : gm(m) {}

    std::shared_ptr<PCB> create(const std::vector<Word>& program,
                                const std::string& name);
    void finish(int id);
    std::shared_ptr<PCB> getById(int id);

    const std::vector<std::shared_ptr<PCB>>& getAll() const { return processes; }
    const std::list<std::shared_ptr<PCB>>& getReady() const { return ready; }
    std::shared_ptr<PCB> getRunning() const { return running; }

    void setRunning(std::shared_ptr<PCB> pcb) { running = std::move(pcb); }
    void addToReady(std::shared_ptr<PCB> pcb);
    bool removeFromReady(int id);

    int nextProcessId() const { return nextId; }
};