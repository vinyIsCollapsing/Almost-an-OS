#include "CPU.hpp"
#include "../os/InterruptHandler.hpp"
#include "../os/SysCallHandler.hpp"

Interrupts CPU::run(int delta) {
    int executed = 0;

    while (executed < delta) {
        // FETCH
        int physical = translate(ctx.pc);
        if (!legal(physical)) {
            ctx.irpt = Interrupts::intInvalidAddress;
            return ctx.irpt;
        }
        ctx.ir = mem.m[physical];

        if (debug) {
            std::cout << "pc: " << ctx.pc << " exec: ";
            mem.dump(physical);
        }

        // EXECUTE
        switch (ctx.ir.opc) {
            case Opcode::LDI:
                ctx.reg[ctx.ir.r1] = ctx.ir.p;
                ctx.pc++;
                break;

            case Opcode::LDD: {
                int e = translate(ctx.ir.p);
                if (!legal(e)) { ctx.irpt = Interrupts::intInvalidAddress; break; }
                ctx.reg[ctx.ir.r1] = mem.m[e].p;
                ctx.pc++;
                break;
            }

            case Opcode::LDX: {
                int e = translate(ctx.reg[ctx.ir.r2]);
                if (!legal(e)) { ctx.irpt = Interrupts::intInvalidAddress; break; }
                ctx.reg[ctx.ir.r1] = mem.m[e].p;
                ctx.pc++;
                break;
            }

            case Opcode::STD: {
                int e = translate(ctx.ir.p);
                if (!legal(e)) { ctx.irpt = Interrupts::intInvalidAddress; break; }
                mem.m[e].opc = Opcode::DATA;
                mem.m[e].p   = ctx.reg[ctx.ir.r1];
                ctx.pc++;
                break;
            }

            case Opcode::STX: {
                int e = translate(ctx.reg[ctx.ir.r1]);
                if (!legal(e)) { ctx.irpt = Interrupts::intInvalidAddress; break; }
                mem.m[e].opc = Opcode::DATA;
                mem.m[e].p   = ctx.reg[ctx.ir.r2];
                ctx.pc++;
                break;
            }

            case Opcode::MOVE:
                ctx.reg[ctx.ir.r1] = ctx.reg[ctx.ir.r2];
                ctx.pc++;
                break;

            case Opcode::ADD: {
                int v = ctx.reg[ctx.ir.r1] + ctx.reg[ctx.ir.r2];
                if (testOverflow(v)) { ctx.reg[ctx.ir.r1] = v; ctx.pc++; }
                break;
            }
            case Opcode::ADDI: {
                int v = ctx.reg[ctx.ir.r1] + ctx.ir.p;
                if (testOverflow(v)) { ctx.reg[ctx.ir.r1] = v; ctx.pc++; }
                break;
            }
            case Opcode::SUB: {
                int v = ctx.reg[ctx.ir.r1] - ctx.reg[ctx.ir.r2];
                if (testOverflow(v)) { ctx.reg[ctx.ir.r1] = v; ctx.pc++; }
                break;
            }
            case Opcode::SUBI: {
                int v = ctx.reg[ctx.ir.r1] - ctx.ir.p;
                if (testOverflow(v)) { ctx.reg[ctx.ir.r1] = v; ctx.pc++; }
                break;
            }
            case Opcode::MULT: {
                int v = ctx.reg[ctx.ir.r1] * ctx.reg[ctx.ir.r2];
                if (testOverflow(v)) { ctx.reg[ctx.ir.r1] = v; ctx.pc++; }
                break;
            }

            case Opcode::JMP:   ctx.pc = ctx.ir.p; break;
            case Opcode::JMPI:  ctx.pc = ctx.reg[ctx.ir.r1]; break;

            case Opcode::JMPIG:
                ctx.pc = (ctx.reg[ctx.ir.r2] > 0) ? ctx.reg[ctx.ir.r1] : ctx.pc + 1;
                break;
            case Opcode::JMPIL:
                ctx.pc = (ctx.reg[ctx.ir.r2] < 0) ? ctx.reg[ctx.ir.r1] : ctx.pc + 1;
                break;
            case Opcode::JMPIE:
                ctx.pc = (ctx.reg[ctx.ir.r2] == 0) ? ctx.reg[ctx.ir.r1] : ctx.pc + 1;
                break;

            case Opcode::JMPIGK:
                ctx.pc = (ctx.reg[ctx.ir.r2] > 0) ? ctx.ir.p : ctx.pc + 1;
                break;
            case Opcode::JMPILK:
                ctx.pc = (ctx.reg[ctx.ir.r2] < 0) ? ctx.ir.p : ctx.pc + 1;
                break;
            case Opcode::JMPIEK:
                ctx.pc = (ctx.reg[ctx.ir.r2] == 0) ? ctx.ir.p : ctx.pc + 1;
                break;
            case Opcode::JMPIGT:
                ctx.pc = (ctx.reg[ctx.ir.r1] > ctx.reg[ctx.ir.r2]) ? ctx.ir.p : ctx.pc + 1;
                break;

            case Opcode::JMPIM: {
                int e = translate(ctx.ir.p);
                if (!legal(e)) { ctx.irpt = Interrupts::intInvalidAddress; break; }
                ctx.pc = mem.m[e].p;
                break;
            }
            case Opcode::JMPIGM: {
                int e = translate(ctx.ir.p);
                if (!legal(e)) { ctx.irpt = Interrupts::intInvalidAddress; break; }
                ctx.pc = (ctx.reg[ctx.ir.r2] > 0) ? mem.m[e].p : ctx.pc + 1;
                break;
            }
            case Opcode::JMPILM: {
                int e = translate(ctx.ir.p);
                if (!legal(e)) { ctx.irpt = Interrupts::intInvalidAddress; break; }
                ctx.pc = (ctx.reg[ctx.ir.r2] < 0) ? mem.m[e].p : ctx.pc + 1;
                break;
            }
            case Opcode::JMPIEM: {
                int e = translate(ctx.ir.p);
                if (!legal(e)) { ctx.irpt = Interrupts::intInvalidAddress; break; }
                ctx.pc = (ctx.reg[ctx.ir.r2] == 0) ? mem.m[e].p : ctx.pc + 1;
                break;
            }

            case Opcode::STOP:
                ctx.irpt = Interrupts::intSTOP;
                return ctx.irpt;

            case Opcode::DATA:
                ctx.irpt = Interrupts::intInvalidInstruction;
                break;

            case Opcode::TRAP: {
                SysCallResult r = sc.handle(ctx, *pages, tamPg);
                if (r.blocking) {
                    ctx.pc++;  // proceeds past the TRAP
                    return Interrupts::intIO;  // signals a block to the scheduler
                }
                ctx.pc++;
                break;
            }

            default:
                ctx.irpt = Interrupts::intInvalidInstruction;
                break;
        }

        executed++;

        if (ctx.irpt != Interrupts::noInterrupt) {
            Interrupts i = ctx.irpt;
            ctx.irpt = Interrupts::noInterrupt;
            return i;
        }
    }

    return Interrupts::intTimer;
}