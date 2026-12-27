#pragma once
#include <memory>
#include <string>
#include <vector>
#include "PCB.hpp"
#include "MemoryManager.hpp"

class ProcessManager {
    MemoryManager& gm;
    std::vector<std::shared_ptr<PCB>> processes;
    int nextId = 0;

public:
    explicit ProcessManager(MemoryManager& m) : gm(m) {}

    std::shared_ptr<PCB> create(const std::vector<Word>& program,
                                const std::string& name);
    void finish(int id);
    std::shared_ptr<PCB> getById(int id);
    const std::vector<std::shared_ptr<PCB>>& getAll() const { return processes; }
    int nextProcessId() const { return nextId; }
};