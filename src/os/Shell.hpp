#pragma once
#include <memory>
#include <string>

class System;

class Shell {
    System& sys;
public:
    explicit Shell(System& s) : sys(s) {}
    void run();

private:
    void printHelp() const;
    void listPrograms() const;
    void listProcesses() const;
    void createProcess(const std::string& name);
    void executeProcess(int id);
    void dumpProcess(int id) const;
    void deallocateProcess(int id);
    void dumpMemory(int start, int end) const;
};