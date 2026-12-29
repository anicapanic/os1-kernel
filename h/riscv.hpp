#pragma once
#include "../lib/hw.h"

class Riscv{
public:
    static void setStvec(uint64 addr);
    static uint64 getSepc();
    static void setSepc(uint64 value);
    static uint64 getScause();
    static uint64 getSstatus();
    static void setSstatus(uint64 value);
    static void disableInterrupts();
    static void halt();
};
