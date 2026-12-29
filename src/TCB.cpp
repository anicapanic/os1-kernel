#include "../h/TCB.hpp"
#include "../h/riscv.hpp"
#include "../h/Scheduler.hpp"
#include "../lib/hw.h"
#include "../h/syscall_c.h"

void userThreadEntry() {
    TCB* current=Scheduler::running;
    current->body(current->arg);
    thread_exit();
}

TCB::TCB(void (*body)(void*), void* arg,void* stackSpace)
    :body(body), arg(arg), stackSpace(stackSpace), state(ThreadState::READY),
    next(nullptr), wakeupStatus(0), requestedAmount(0){
    if (body!=nullptr) {
        context.sp=(uint64)stackSpace;
        context.ra=(uint64)threadWrapper;
    }

}

void threadWrapper() {
    uint64 sstatus=Riscv::getSstatus();
    sstatus&=~SSTATUS_SPP;
    Riscv::setSstatus(sstatus);
    Riscv::setSepc((uint64)userThreadEntry);
    asm volatile("sret");
}
