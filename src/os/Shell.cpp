#include "Shell.hpp"
#include <sstream>
#include <iostream>
#include <limits>
#include <map>
#include "../programs/Programs.hpp"
#include "../System.hpp"

namespace {

const char* stateName(ProcessState s) {
    switch (s) {
        case ProcessState::READY:     return "READY";
        case ProcessState::RUNNING:   return "RUNNING";
        case ProcessState::BLOCKED:   return "BLOCKED";
        case ProcessState::FINISHED:  return "FINISHED";
    }
    return "?";
}

const std::map<std::string, const std::vector<Word>*>& programTable() {
    static const std::map<std::string, const std::vector<Word>*> table = {
        {"factorial",     &Programs::factorial},
        {"minimal",       &Programs::minimal},
        {"fibonacci10",   &Programs::fibonacci10},
        {"factorialTrap", &Programs::factorialTrap},
        {"fibonacciTrap", &Programs::fibonacciTrap},
        {"factorialSafe", &Programs::factorialSafe},
        {"bubbleSort",    &Programs::bubbleSort},
    };
    return table;
}

}  // namespace

void Shell::run() {
    std::string line;
    while (true) {
        std::cout << "> " << std::flush;
        if (!std::getline(std::cin, line)) break;
        if (line.empty()) continue;

        std::istringstream iss(line);
        std::string cmd;
        iss >> cmd;

        if (cmd == "exit" || cmd == "quit") break;
        else if (cmd == "help")            printHelp();
        else if (cmd == "programs")        listPrograms();
        else if (cmd == "list")            listProcesses();
        else if (cmd == "create") {
            std::string name; iss >> name;
            createProcess(name);
        }
        else if (cmd == "execute") {
            std::cout << "[SHELL] 'execute' is deprecated in T2B. "
                << "Use 'create <program>' (auto-scheduled) or 'wait'.\n";
        }
        else if (cmd == "dump") {
            int id; iss >> id;
            dumpProcess(id);
        }
        else if (cmd == "deallocate") {
            int id; iss >> id;
            deallocateProcess(id);
        }
        else if (cmd == "dumpMem") {
            int start, end; iss >> start >> end;
            dumpMemory(start, end);
        }
        else if (cmd == "trace") {
            std::string mode; iss >> mode;
            if (mode == "on")  sys.cpu.setDebug(true);
            else if (mode == "off") sys.cpu.setDebug(false);
            else std::cout << "Usage: trace on|off\n";
        }
        else if (cmd == "wait") {
            std::cout << "[SHELL] waiting for all processes to finish...\n";
            sys.sched.waitForAll();
            std::cout << "[SHELL] all processes finished\n";
        }
        else if (cmd == "delta") {
            int d; iss >> d;
            if (d > 0) {
                sys.sched.setDelta(d);
                std::cout << "Delta set to " << d << " instructions\n";
            } else {
                std::cout << "Usage: delta <positive_int>\n";
            }
        }
        else if (cmd == "sched") {
            std::string mode; iss >> mode;
            if (mode == "on")  sys.sched.setVerbose(true);
            else if (mode == "off") sys.sched.setVerbose(false);
            else std::cout << "Usage: sched on|off\n";
        }
        else {
            std::cout << "Unknown command: " << cmd << "\n";
            std::cout << "Type 'help'\n";
        }
    }
}

void Shell::printHelp() const {
    std::cout <<
        "Commands:\n"
        "  programs              list available programs\n"
        "  create <program>      create process from named program\n"
        "  list                  list all processes\n"
        "  dump <id>             dump process PCB and memory\n"
        "  deallocate <id>       remove process\n"
        "  dumpMem <start> <end> dump memory region\n"
        "  wait                  block until all processes finish\n"
        "  delta <n>             set time slice (instructions)\n"
        "  sched on|off          toggle scheduler trace output\n"
        "  trace on|off          toggle instruction trace\n"
        "  exit                  quit\n";
}

void Shell::listPrograms() const {
    for (const auto& kv : programTable())
        std::cout << "  " << kv.first << "\n";
}

void Shell::listProcesses() const {
    std::lock_guard<std::mutex> lk(const_cast<Scheduler&>(sys.sched).getMutex());
    const auto& all = sys.pm.getAll();
    if (all.empty()) {
        std::cout << "(no processes)\n";
        return;
    }
    std::cout << "Processes:\n";
    for (const auto& p : all) {
        std::cout << "  id=" << p->id
                  << "  name=" << p->progName
                  << "  state=" << stateName(p->state)
                  << "  pc=" << p->context.pc
                  << "  pages=[";
        for (size_t i = 0; i < p->pages.size(); ++i) {
            if (i) std::cout << ",";
            std::cout << p->pages[i];
        }
        std::cout << "]\n";
    }
}

void Shell::createProcess(const std::string& name) {
    auto it = programTable().find(name);
    if (it == programTable().end()) {
        std::cout << "Unknown program: " << name << "\n";
        return;
    }
    auto pcb = sys.pm.create(*it->second, name);
    if (!pcb) {
        std::cout << "Failed to create process\n";
        return;
    }
    sys.sched.submit(pcb);  // auto-schedule
    std::cout << "Created process id=" << pcb->id
              << " (" << name << ")\n";
}

void Shell::dumpProcess(int id) const {
    std::lock_guard<std::mutex> lk(const_cast<Scheduler&>(sys.sched).getMutex());
    auto pcb = sys.pm.getById(id);
    if (!pcb) {
        std::cout << "Process " << id << " not found\n";
        return;
    }

    std::cout << "=== PCB of process " << pcb->id << " ===\n";
    std::cout << "  progName: " << pcb->progName << "\n";
    std::cout << "  state:    " << stateName(pcb->state) << "\n";
    std::cout << "  pc:       " << pcb->context.pc << "\n";
    std::cout << "  ir:       [" << opcodeName(pcb->context.ir.opc)
              << ", " << pcb->context.ir.r1
              << ", " << pcb->context.ir.r2
              << ", " << pcb->context.ir.p << "]\n";
    std::cout << "  regs:     ";
    for (int i = 0; i < 10; ++i) {
        std::cout << "r" << i << "=" << pcb->context.reg[i];
        if (i < 9) std::cout << " ";
    }
    std::cout << "\n";
    std::cout << "  pages:    ";
    for (int f : pcb->pages) std::cout << f << " ";
    std::cout << "\n";

    std::cout << "\nMemory pages:\n";
    for (size_t i = 0; i < pcb->pages.size(); ++i) {
        int frame = pcb->pages[i];
        std::cout << "  page " << i << " -> frame " << frame << "\n";
        sys.mem.dump(frame * sys.mm.tamPg,
                     (frame + 1) * sys.mm.tamPg);
    }
}

void Shell::deallocateProcess(int id) {
    std::lock_guard<std::mutex> lk(sys.sched.getMutex());
    auto pcb = sys.pm.getById(id);
    if (!pcb) { std::cout << "Process " << id << " not found\n"; return; }
    if (pcb->state == ProcessState::RUNNING ||
        pcb->state == ProcessState::BLOCKED) {
        std::cout << "Cannot deallocate process " << id
                  << " (state=" << stateName(pcb->state) << ")\n";
        return;
    }
    sys.pm.finish(id);
    std::cout << "Deallocated process " << id << "\n";
}

void Shell::dumpMemory(int start, int end) const {
    std::lock_guard<std::mutex> lk(const_cast<Scheduler&>(sys.sched).getMutex());
    sys.mem.dump(start, end + 1);
}