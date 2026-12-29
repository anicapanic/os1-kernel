#pragma once
#include "../h/syscall_c.h"

void* operator new(size_t size);
void operator delete(void* ptr);

class Thread {
public:
    Thread(void (*body)(void*), void* arg);
    virtual ~Thread();
    int start();
    static void dispatch();
protected:
    Thread();
    virtual void run(){}
private:
    static void trampoline(void* arg);
    thread_t myHandle;
    void (*body)(void*);
    void* arg;
};

class Semaphore {
public:
    Semaphore(unsigned init=1);
    virtual ~Semaphore();
    int wait();
    int signal();
    int waitN(unsigned n);
    int signalN(unsigned n);
private:
    sem_t myHandle;
};

class Console {
public:
    static char getc();
    static void putc(char);
};
