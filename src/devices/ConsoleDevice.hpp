#pragma once
#include <atomic>
#include <condition_variable>
#include <functional>
#include <iostream>
#include <mutex>
#include <queue>
#include <thread>
#include <limits>
#include "../hw/Memory.hpp"

struct IORequest {
    int pid = -1;
    int op  = 0;        // 1 = IN, 2 = OUT
    int physAddr = -1;  // physical memory address (already translated)
};

class ConsoleDevice {
    Memory& mem;
    std::queue<IORequest> queue;
    std::mutex mtx;
    std::condition_variable cv;
    std::thread worker;
    std::atomic<bool> running{false};
    std::function<void(int)> onIODone;  // called with pid when IO completes

public:
    explicit ConsoleDevice(Memory& m) : mem(m) {}

    void setOnIODone(std::function<void(int)> cb) { onIODone = std::move(cb); }

    void start() {
        std::cout << "[CONSOLE] starting worker thread\n" << std::flush;
        running = true;
        worker = std::thread([this] { loop(); });
    }

    void stop() {
        running = false;
        cv.notify_all();
        if (worker.joinable()) worker.join();
    }

    void submit(IORequest req) {
        {
            std::lock_guard<std::mutex> lk(mtx);
            queue.push(req);
        }
        cv.notify_one();
    }

private:
    void loop() {
        while (running) {
            IORequest req;
            {
                std::unique_lock<std::mutex> lk(mtx);
                cv.wait(lk, [&]{ return !queue.empty() || !running; });
                if (!running && queue.empty()) break;
                if (queue.empty()) continue;
                req = queue.front();
                queue.pop();
            }

            if (req.op == 1) {  // IN
                int v = 0;
                while (true) {
                    std::cout << "\n[CONSOLE IN pid " << req.pid << "]: " << std::flush;
                    if (std::cin >> v) {
                        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                        break;
                    }
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "[CONSOLE] invalid input, try again\n";
                }
                mem.m[req.physAddr].opc = Opcode::DATA;
                mem.m[req.physAddr].p   = v;
            } else if (req.op == 2) {  // OUT
                std::cout << "\n[CONSOLE OUT pid " << req.pid << "]: "
                          << mem.m[req.physAddr].p << "\n" << std::flush;
            }

            if (onIODone) onIODone(req.pid);
        }
    }
};