#pragma once
#include "../hw/Opcode.hpp"


class InterruptHandler {
public:
    // Does not crash the system. It just logs the event. The scheduler decides what to do.
    void handle(Interrupts irpt, int pc) {
        switch (irpt) {
            case Interrupts::intSTOP:
                std::cout << "[INT] STOP at pc " << pc << "\n";
                break;
            case Interrupts::intInvalidAddress:
                std::cout << "[INT] Invalid address at pc " << pc << "\n";
                break;
            case Interrupts::intInvalidInstruction:
                std::cout << "[INT] Invalid instruction at pc " << pc << "\n";
                break;
            case Interrupts::intOverflow:
                std::cout << "[INT] Overflow at pc " << pc << "\n";
                break;
            case Interrupts::intTimer:
                std::cout << "[INT] Timer on PC " << pc << "\n";
                break;
            case Interrupts::intIO:
                std::cout << "[INT] IO on PC " << pc << "\n";
                break;
            default: break;
        }
    }
};