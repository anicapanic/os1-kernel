#pragma  once
#include "../lib/hw.h"

enum class ThreadState {READY, RUNNING, BLOCKED, FINISHED};

struct Context {
    uint64 ra;
    uint64 sp;
    uint64 s0, s1, s2, s3, s4, s5, s6, s7, s8, s9, s10, s11;
    uint64 sepc;
    uint64 sstatus;
};

extern "C" void contextSwitch(Context* oldContext, Context* newContext);
extern "C" void threadWrapper();

static const uint64 SSTATUS_SPP=(1ULL<<8);

class TCB {
public:
    TCB(void (*body)(void*), void* arg, void* stackSpace);

    Context context;
    void (*body)(void*);
    void* arg;
    void* stackSpace;
    ThreadState state;
    TCB* next;
    int wakeupStatus;
	unsigned requestedAmount;
};
