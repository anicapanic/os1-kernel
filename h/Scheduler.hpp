#pragma once
#include "../h/TCB.hpp"

class Scheduler {
public:
        static void put(TCB* tcb);
        static TCB* get();
        static void dispatch();
        static TCB* running;
        static int threadCount;
private:
        static TCB* head;
        static TCB* tail;
        static TCB* zombie;
};
