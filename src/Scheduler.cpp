#include "../h/Scheduler.hpp"
#include "../h/riscv.hpp"
#include "../lib/hw.h"
#include "../h/MemoryAllocator.hpp"

void printString(const char*);

TCB* Scheduler::running=nullptr;
TCB* Scheduler::head=nullptr;
TCB* Scheduler::tail=nullptr;
TCB* Scheduler::zombie=nullptr;
int Scheduler::threadCount=0;

void Scheduler::put(TCB *tcb) {
    tcb->next=nullptr;
    if (tail==nullptr) {
        head=tail=tcb;
    }else {
        tail->next=tcb;
        tail=tcb;
    }
}

TCB * Scheduler::get() {
    if (head==nullptr) return nullptr;
    TCB* tcb=head;
    head=head->next;
    if (head==nullptr) tail=nullptr;
    return tcb;
}

void Scheduler::dispatch() {
    if (zombie!=nullptr) {
        void* stackBase=(void*)((uint64)zombie->stackSpace-DEFAULT_STACK_SIZE);
        MemoryAllocator::deallocate((stackBase));
        zombie->~TCB();
        MemoryAllocator::deallocate(zombie);
        zombie=nullptr;
    }
    TCB* old=running;
    old->context.sepc=Riscv::getSepc();
    old->context.sstatus=Riscv::getSstatus();

    if (old->state==ThreadState::RUNNING) {
        old->state=ThreadState::READY;
        put(old);
    }
    else if (old->state==ThreadState::FINISHED){
        zombie=old;
    }

    running=get();
    running->state=ThreadState::RUNNING;
    contextSwitch(&old->context, &running->context);

    if (zombie!=nullptr) {
        void* stackBase=(void*)((uint64)zombie->stackSpace-DEFAULT_STACK_SIZE);
        MemoryAllocator::deallocate((stackBase));
        zombie->~TCB();
        MemoryAllocator::deallocate(zombie);
        zombie=nullptr;
    }

    Riscv::setSepc(running->context.sepc);
    Riscv::setSstatus(running->context.sstatus);
}
