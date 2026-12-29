# Almost-an-OS

A small educational operating system built in C++17 for the Operating Systems
course at PUCRS (Escola Politécnica). It includes a virtual machine with
paged memory, a memory manager, a process manager, an interrupt/syscall
layer and an interactive shell.

> **Status:** Work in progress. This repository currently covers the
> T1A milestone (paged memory + process creation) and part of T1B (interrupts
> and synchronous `TRAP` syscalls). Scheduler (T2A) and concurrent I/O (T2B)
> are planned next.

---

## AI disclosure

This C++17 codebase is a **port of an existing Java implementation** originally
written by the authors as coursework for the same course. The translation from
Java to C++17 was done with the assistance of an AI coding assistant
(Deepseek), under the authors' review and guidance. The AI was used
to:

- translate classes and enums from Java to C++17;
- reorganize the project layout (hardware / OS / programs);

---

## About the project

The virtual machine follows the PUCRS VM specification:

- **Memory:** 1024 words, paged (default page size = 8 words → 128 frames).
- **CPU:** 8 general-purpose registers (`r0`–`r7`) plus `r8`/`r9` used for
  syscall arguments, a program counter (`pc`), an instruction register (`ir`)
  and a small set of interrupt codes.
- **Addressing:** every memory access is translated from a logical address
  to a physical address through the running process's page table.
- **Interrupts:** invalid address, invalid instruction, arithmetic overflow,
  `STOP`.
- **Syscalls (`TRAP`):** `reg[8] == 1` → `IN`, `reg[8] == 2` → `OUT`,
  with the operand address in `reg[9]`.

The shell lets you create processes from built-in programs, list them,
execute them, dump their PCB + memory, deallocate them and toggle an
instruction trace.

---

## Architecture

```text
+----------------------+        +----------------------+
|        Shell         | -----> |     System (OS)      |
|  create/execute/...  |        |  wires HW + OS parts |
+----------------------+        +----------+-----------+
                                           |
              +----------------------------+----------------------------+
              |                            |                            |
       +------v------+              +------v------+              +------v------+
       |   Memory    |              |     CPU     |              | ProcessMgr  |
       |  + frames   | <----------> |  run()      | <----------> |   (PCB +    |
       |  + pages    |   translate  |  context    |   context    |   pages)    |
       +------+------+              +------+------+              +------+------+
              |                            |                            |
              |                     +------v------+              +------v------+
              |                     | Interrupt   |              | MemoryMgr   |
              |                     | Handler     |              | (frames)    |
              |                     +------+------+              +-------------+
              |                            |
              |                     +------v------+
              |                     | SysCall     |
              |                     | Handler     |
              |                     | (IN / OUT)  |
              |                     +-------------+
              |
       +------v------+
       | Programs    |
       | (factorial, |
       | fibonacci,  |
       | bubbleSort) |
       +-------------+
```

---

## Project layout

```text
.
├── CMakeLists.txt
├── main.cpp
├── README.md
└── src/
    ├── System.hpp              # wires hardware and OS components
    ├── hw/
    │   ├── Opcode.hpp          # instruction set + interrupt codes
    │   ├── Word.hpp            # memory word (opcode, r1, r2, p)
    │   ├── Memory.hpp          # physical memory + dump helpers
    │   ├── CPUContext.hpp      # pc, ir, registers, interrupt, base, limit
    │   ├── CPU.hpp
    │   └── CPU.cpp             # instruction cycle + page translation
    ├── os/
    │   ├── PCB.hpp             # process control block
    │   ├── MemoryManager.hpp   # frame allocator + page tables
    │   ├── ProcessManager.hpp  # create / finish / lookup processes
    │   ├── ProcessManager.cpp
    │   ├── InterruptHandler.hpp
    │   ├── SysCallHandler.hpp  # TRAP IN/OUT (with address translation)
    │   ├── Shell.hpp
    │   └── Shell.cpp           # interactive shell
    └── programs/
        └── Programs.hpp        # example programs as Word arrays
```

---

## Build

Requirements: a C++17 compiler and CMake ≥ 3.16.

```bash
cmake -S . -B build
cmake --build build
./build/almost-os
```

The executable reads commands from stdin. Type `help` to see the list.

---

## Shell commands

| Command                  | Description                                        |
|--------------------------|----------------------------------------------------|
| `programs`               | List available built-in programs                   |
| `create <program>`       | Create a process from a named program              |
| `list`                   | List all processes (id, name, state, pc, pages)    |
| `dump <id>`              | Dump the PCB and each memory page of the process   |
| `deallocate <id>`        | Remove a process and free its frames               |
| `dumpMem <start> <end>`  | Dump a physical memory region (inclusive)          |
| `execute <id>`           | Run a process until `STOP`                         |
| `trace on` / `trace off` | Toggle per-instruction trace                       |
| `exit`                   | Quit                                               |

### Example session

```text
> programs
  factorial
  minimal
  fibonacci10
  factorialTrap
  fibonacciTrap
  factorialSafe
  bubbleSort

> create factorial
Created process id=0 (factorial)

> execute 0
Process 0 stopped: intSTOP

> dump 0
Process 0 (factorial)
  state: READY
  pc:    10
  pages: 0 1

  page 0 -> frame 0
0: [ LDI, 0, -1, 4 ]
...
10: [ DATA, -1, -1, 24 ]      # 4! = 24

> deallocate 0
Deallocated process 0

> exit
```

---

## Built-in programs

| Name            | Description                                                |
|-----------------|------------------------------------------------------------|
| `factorial`     | Computes 4! and stores the result at position 10           |
| `minimal`       | Writes `999` to positions 10–14                            |
| `fibonacci10`   | Generates the first 10 Fibonacci numbers                   |
| `factorialTrap` | Computes 7! and prints it via `TRAP OUT`                   |
| `fibonacciTrap` | Reads `n` via `TRAP IN` and prints `n` Fibonacci numbers   |
| `factorialSafe` | Negative-safe factorial, writes result at position 15      |
| `bubbleSort`    | Bubble sort over a 5-element array at positions 46–50      |

The programs use the PUCRS VM instruction set: `LDI`, `LDD`, `STD`, `LDX`,
`STX`, `MOVE`, `ADD`, `ADDI`, `SUB`, `SUBI`, `MULT`, `JMP`, `JMPI`,
`JMPIG`, `JMPIL`, `JMPIE`, `JMPIGK`, `JMPILK`, `JMPIEK`, `JMPIGT`,
`JMPIM`, `JMPIGM`, `JMPILM`, `JMPIEM`, `STOP`, `DATA` and `TRAP`.

---

## Bugs fixed during the port

The original Java version had several issues that were corrected while
porting. They are documented here for transparency and as a record of the
translation work:

1. `legal()` always returned `true` (`||` used where `&&` was intended).
2. The translated physical address was computed **once**, before the
   instruction loop, so every instruction after the first executed from the
   same physical position.
3. `JMPIM` incremented `pc` twice, jumping to the wrong address.
4. Arithmetic overflow did not advance `pc`, causing an infinite loop.
5. `SysCallHandler` wrote/read directly at `m[reg[9]]` without translating
   the logical address through the page table.
6. `ProcessManager.create()` dereferenced a null PCB when allocation failed,
   crashing the system.
7. `deallocate` removed the frames but did not remove the process from the
   process list.
8. `execute` did not actually run the process — the `cpu.run()` call was
   commented out in the original code.
9. Programs `minimal`, `factorialTrap`, `fibonacciTrap` and `bubbleSort`
   wrote to memory positions beyond their allocated pages, relying on the
   always-true `legal()` check from the original Java. With correct page
   translation, those writes raise `intEnderecoInvalido`. Fixed by either
   padding the program tail with `DATA` or relocating its far positions
   into the program's own address range.

---


## References

- PUCRS Operating Systems course material (VM specification, scheduling and
  concurrency assignments) — Prof. Fernando Luís Dotti.
