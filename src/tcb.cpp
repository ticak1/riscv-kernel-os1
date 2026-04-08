
#include "../h/syscall_c.h"

TCB *TCB::running = nullptr;
int TCB::ID_const = 0;

TCB::TCB(Body body, void* arg, uint64* stack_space) {

    this->body = body;
    this->finished = false;
    this->blocked = false;
    this->stack = stack_space;
    this->arg = arg;
    this->id = ID_const++;
    this->context = {
            (uint64) &threadWrapper,
            stack != nullptr ? (uint64) &stack[STACK_SIZE] : 0
    };
}


TCB *TCB::createThread(Body body, void* arg, uint64* stack_space) {

    TCB* tcb = new TCB(body, arg, stack_space);
    if(body != nullptr) {
        Scheduler::put(tcb);
    }
    return tcb;
}

void TCB::yield() {

    Riscv::w_a0(Riscv::THREAD_DISPATCH_SYSCALL);
    __asm__ volatile ("ecall");

}

void TCB::dispatch() {

    TCB *old = running;
    if (!old->isFinished() && !old->isBlocked()) {
        Scheduler::put(old);
    }
    running = Scheduler::get();
    if(old != running) {
        TCB::contextSwitch(&old->context, &running->context);
    }
}

void TCB::threadWrapper() {

    Riscv::popSppSpie();
    running->body(running->arg);
    thread_exit();
}

void TCB::thread_start(TCB *thread) {

    Scheduler::put(thread);
}

TCB *TCB::createThreadAndDontStart(TCB::Body body, void *arg, uint64 *stack_space) {
    TCB* tcb = new TCB(body, arg, stack_space);
    return tcb;
}

int TCB::get_id(TCB *thread) {
    return thread->id;
}
