#pragma once
#include "../h/TCB.hpp"

class KSemaphore {
public:
    KSemaphore(int initialValue);
    int wait();
    void signal();
    void closeAll();
	int waitN(unsigned n);
	void signalN(unsigned n);
private:
    int value;
    TCB* blockedHead;
    TCB* blockedTail;
};
