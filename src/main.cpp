#include "../lib/hw.h"
#include "../h/riscv.hpp"
#include "../h/MemoryAllocator.hpp"
#include "../h/syscall_c.h"
#include "../h/TCB.hpp"
#include "../h/Scheduler.hpp"


extern "C" void trapEntry(); //trap.S
inline void* operator new(size_t, void* ptr) noexcept {return ptr;}

void userMain();

void userMainWrapper(void* arg) {
    userMain();
}

extern "C" void main(){

    MemoryAllocator::initialize();
    Riscv::setStvec((uint64)&trapEntry);
    Riscv::disableInterrupts();

    void* mainTcbMemory=MemoryAllocator::allocate(sizeof(TCB));
    TCB* mainTcb=new (mainTcbMemory) TCB(nullptr, nullptr, nullptr);
    mainTcb->state=ThreadState::RUNNING;
    Scheduler::running=mainTcb;

    thread_t userMainHandle;
    thread_create(&userMainHandle, userMainWrapper, nullptr);

    while (Scheduler::threadCount>0) {
        thread_dispatch();
    }

    Riscv::halt();

}
