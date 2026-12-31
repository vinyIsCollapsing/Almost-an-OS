#pragma once
#include <atomic>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <thread>
#include "ProcessManager.hpp"
#include "../hw/CPU.hpp"
#include "../devices/ConsoleDevice.hpp"

class Scheduler{
    ProcessManager& pm;
    CPU& cpu;
    ConsoleDevice& console;

    std::atomic<int> delta = {10};         // Instructions per time slice
    std::atomic<bool> verbose = {true};

    std::thread cpuThread;
    std::mutex mtx;
    std::condition_variable cv;
    std::atomic<bool> running{false};
    std::atomic<bool> stopRequested{false};

public:
    Scheduler(ProcessManager& pm, CPU& c, ConsoleDevice& cd) : pm(pm), cpu(c), console(cd) {
        console.setOnIODone([this](int pid) { this->onIODone(pid); });
    }

    void    setDelta(int d)     { delta .store(d); }
    int     getDelta() const    { return delta.load(); }
    void    setVerbose(bool v)  { verbose.store(v); }
    bool    isVerbose() const   { return verbose; }

    void start();
    void stop();

    // Called by Shell, create to schedule a newly created process
    void submit(std::shared_ptr<PCB> pcb);
    // Block the caller until no process is READY/RUNNING/BLOCKED
    void waitForAll();
    // Called by consoleDevice when IO completes
    void onIODone(int pid);

    std::mutex& getMutex() {return mtx; }

private:
    void cpuLoop();
    void pickNextAndRun();
};