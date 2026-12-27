#pragma once
#include <string>
#include <vector>
#include "../hw/CPUContext.hpp"

enum class ProcessState { READY, RUNNING, BLOCKED, FINISHED };

struct PCB {
    int id = 0;
    std::string progName;
    std::vector<int> pages;
    ProcessState state = ProcessState::READY;
    CPUContext context;
};