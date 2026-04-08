#include "../h/semaphore.hpp"

Sem::Sem(unsigned init) {
    this->val = init;
    this->closed = false;
}

Sem* Sem::open(unsigned init) {
    Sem* newSem = new Sem(init);
    return newSem;
}

int Sem::close() {
    if (this->closed) {
        return -1;
    }
    this->closed = true;

    while (this->blockedThreads.peekFirst()) {
        TCB* tcb = blockedThreads.removeFirst();
        tcb->setBlocked(false);
        Scheduler::put(tcb);
    }

    return 0;
}

int Sem::wait() {
    if (this->closed) {
        return -1;
    }
    if ((int)--val < 0) {
        TCB::running->setBlocked(true);
        blockedThreads.addLast(TCB::running);
        TCB::dispatch();
        if(this->closed) {
            return -2;
        }
    }
    return 0;
}

int Sem::signal() {
    if(this->closed) {
        return -1;
    }
    if ((int)++val <= 0) {
        TCB *unblockedThread = blockedThreads.removeFirst();
        if (unblockedThread != nullptr) {
            unblockedThread->setBlocked(false);
            Scheduler::put(unblockedThread);
        }
    }
    return 0;
}

int Sem::try_wait() {
    if ((int)val > 0) {
        --val;
        return 1;
    } else if ((int)val <= 0) {
        return 0;
    } else {
        return -1;
    }
}




