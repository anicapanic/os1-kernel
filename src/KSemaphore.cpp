#include "../h/KSemaphore.hpp"
#include "../h/Scheduler.hpp"

KSemaphore::KSemaphore(int initialValue)
    :value(initialValue), blockedHead(nullptr), blockedTail(nullptr) {}

int KSemaphore::wait() {
	return waitN(1);
}

void KSemaphore::signal() {
	signalN(1);
}

int KSemaphore::waitN(unsigned n) {
	if(value>=(int)n){
		value-=(int)n;
		return 0;
	}
	TCB* current=Scheduler::running;
	current->next=nullptr;
	current->wakeupStatus=0;
	current->requestedAmount=n;
	if(blockedHead==nullptr){
		blockedHead=blockedTail=current;
	}else{
		blockedTail->next=current;
		blockedTail=current;
	}
	current->state=ThreadState::BLOCKED;
	Scheduler::dispatch();
	return current->wakeupStatus;
}

void KSemaphore::signalN(unsigned n){
	value+=(int)n;
	while (blockedHead!=nullptr && value>=(int)blockedHead->requestedAmount) {
		TCB* toWake = blockedHead;
		value-=(int)toWake->requestedAmount;
		blockedHead=blockedHead->next;
		if (blockedHead==nullptr)  blockedTail=nullptr;
		toWake->next=nullptr;
		toWake->wakeupStatus=0;
		toWake->state=ThreadState::READY;
		Scheduler::put(toWake);
	}
}

void KSemaphore::closeAll() {
    TCB* current=blockedHead;
    while (current!=nullptr) {
        TCB* next=current->next;
        current->next=nullptr;
        current->wakeupStatus=-1;
        current->state=ThreadState::READY;
        Scheduler::put(current);
        current=next;
    }
    blockedHead=blockedTail=nullptr;
}
