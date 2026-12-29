#include "../h/riscv.hpp"

void Riscv::setStvec(uint64 addr){
    asm volatile("csrw stvec, %0": : "r"(addr));
}

uint64 Riscv::getSepc(){
    uint64 value;
    asm volatile("csrr %0, sepc": "=r"(value));
    return value;
}

void Riscv::setSepc(uint64 value) {
    asm volatile("csrw sepc, %0": : "r"(value));
}

uint64 Riscv::getScause() {
    uint64 value;
    asm volatile("csrr %0, scause": "=r"(value));
    return value;
}

uint64 Riscv::getSstatus() {
    uint64 value;
    asm volatile("csrr %0, sstatus":"=r"(value));
    return value;
}

void Riscv::setSstatus(uint64 value) {
    asm volatile("csrw sstatus, %0": :"r"(value));
}

void Riscv::disableInterrupts() {
    asm volatile("csrw sie, 0");
}

void Riscv::halt() {
    volatile uint32* haltAddr=(volatile uint32*)0x100000;
    *haltAddr=0x5555;
}
