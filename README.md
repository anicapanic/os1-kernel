# RISC-V Kernel

A small operating system kernel for the RISC-V (RV64) architecture, written in C++ and assembly. Developed as the course project for Operating Systems 1 at the School of Electrical Engineering, University of Belgrade (ETF).

## Features

- **Memory allocator**: first-fit allocation over a free list
- **Threads**: creation, exit, cooperative context switching and cleanup of finished threads
- **Scheduler**: FIFO ready queue
- **Semaphores**: `wait` / `signal`, plus `waitN` / `signalN` for acquiring or releasing several units at once
- **System calls**: user code enters the kernel through `ecall`, handled by a single trap handler
- **Console I/O**: polling-based `getc` / `putc`

Threads switch only when they yield, block or exit. Timer interrupts and preemption are not implemented.

## Architecture

| Layer | Files | Role |
|---|---|---|
| C++ API | `syscall_cpp` | `Thread`, `Semaphore` and `Console` classes |
| C API | `syscall_c` | Functions that wrap `ecall` |
| Trap entry | `trap.S`, `trapHandler` | Switches to kernel code and dispatches system calls |
| Kernel | `Scheduler`, `TCB`, `KSemaphore`, `MemoryAllocator` | Core kernel logic |
| Hardware | `riscv`, `contextSwitch.S` | CSR access and register save/restore |

## Project structure

```
h/      header files
src/    C++ and assembly sources
```

## Building

This repository contains only the code I wrote. The hardware library (`lib/`), the test programs that define `userMain()`, and the Makefile were provided by the course and are not included, so the project does not build on its own.
