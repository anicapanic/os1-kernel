#include "../h/syscall_cpp.hpp"

void *operator new(size_t size) {
    return mem_alloc(size);
}

void operator delete(void* ptr){
    mem_free(ptr);
}

Thread::Thread(void (*body)(void*), void* arg)
    :myHandle(nullptr), body(body), arg(arg){}

Thread::Thread()
    :myHandle(nullptr), body(nullptr), arg(nullptr){}
Thread::~Thread(){}

void Thread::trampoline(void *arg) {
    Thread* self=(Thread*)arg;
    if (self->body!=nullptr) {
        self->body(self->arg);
    }else {
        self->run();
    }
    thread_exit();
}

int Thread::start() {
    return thread_create(&myHandle, trampoline, this);
}

void Thread::dispatch() {
    thread_dispatch();
}

Semaphore::Semaphore(unsigned init) {
    sem_open(&myHandle, init);
}

Semaphore::~Semaphore() {
    sem_close(myHandle);
}

int Semaphore::wait() {
    return sem_wait(myHandle);
}

int Semaphore::signal() {
    return sem_signal(myHandle);
}

int Semaphore::waitN(unsigned n) {
    return sem_wait_n(myHandle, n);
}

int Semaphore::signalN(unsigned n) {
    return sem_signal_n(myHandle, n);
}

char Console::getc() {
    return ::getc();
}

void Console::putc(char c) {
    ::putc(c);
}
