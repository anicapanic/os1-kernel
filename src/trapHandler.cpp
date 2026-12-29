#include "../lib/hw.h"
#include "../h/trapHandler.h"
#include "../h/KSemaphore.hpp"
#include "../h/riscv.hpp"
#include "../h/MemoryAllocator.hpp"
#include "../h/Scheduler.hpp"

inline void* operator new(size_t, void* ptr) noexcept {return ptr;}

uint64 trapHandler(uint64 a0, uint64 a1, uint64 a2, uint64 a3, uint64 a4) {
    uint64 scause=Riscv::getScause();


    if(scause==8 || scause==9){
        Riscv::setSepc(Riscv::getSepc()+4);
        switch(a0){
            case 0x01: {
                size_t sizeBytes=a1*MEM_BLOCK_SIZE;
                return (uint64)MemoryAllocator::allocate(sizeBytes);
            }
            case 0x02:{
                return (uint64)MemoryAllocator::deallocate((void*)a1);
            }
            case 0x11: {
                void* tcbMemory=MemoryAllocator::allocate((sizeof(TCB)));
                if (tcbMemory==nullptr){ return (uint64)-1;}
                TCB* newTcb=new (tcbMemory) TCB((void(*)(void*))a2, (void*)a3, (void*)a4);
                *(TCB**)a1=newTcb;
                Scheduler::put(newTcb);
                Scheduler::threadCount++;
                return 0;
            }
            case 0x12: {
                Scheduler::running->state=ThreadState::FINISHED;
                Scheduler::threadCount--;
                Scheduler::dispatch();
                return 0;
            }
            case 0x13: {
                Scheduler::dispatch();
                return 0;
            }
            case 0x21: {
                void* semMemory=MemoryAllocator::allocate(sizeof(KSemaphore));
                if (semMemory==nullptr) return (uint64)-1;
                KSemaphore* newSem=new (semMemory) KSemaphore((int)a2);
                *(KSemaphore**)a1=newSem;
                return 0;
            }
            case 0x22: {
                if (a1==0) return (uint64)-1;
                KSemaphore* sem=(KSemaphore*)a1;
                sem->closeAll();
                sem->~KSemaphore();
                MemoryAllocator::deallocate(sem);
                return 0;
            }
            case 0x23: {
                if (a1==0) return (uint64)-1;
                return (uint64)((KSemaphore*)a1)->wait();
            }
            case 0x24: {
                if (a1==0) return (uint64)-1;
                ((KSemaphore*)a1)->signal();
                return 0;
            }
            case 0x25: {
                if (a1==0) return (uint64)-1;
                return (uint64)((KSemaphore*)a1)->waitN((unsigned)a2);
            }
            case 0x26: {
                if (a1==0) return (uint64)-1;
                ((KSemaphore*)a1)->signalN((unsigned)a2);
                return 0;
            }
            case 0x41: {

                volatile uint8* txData = (volatile uint8*)CONSOLE_TX_DATA;
                volatile uint8* status = (volatile uint8*)CONSOLE_STATUS;
                while (!(*status & CONSOLE_TX_STATUS_BIT)) {}
                *txData = (char)a1;
                return 0;
            }case 0x42: {
                volatile uint8* rxData = (volatile uint8*)CONSOLE_RX_DATA;
                volatile uint8* status = (volatile uint8*)CONSOLE_STATUS;
                while (!(*status & CONSOLE_RX_STATUS_BIT)){}
                return (uint64)(*rxData);
            }
            default:
                return (uint64)-1;
        }
    }
    while (1){}
}
