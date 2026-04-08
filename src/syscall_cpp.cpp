#include "../h/syscall_cpp.hpp"


void *operator new(uint64 n) {
    return mem_alloc(n);
}

void *operator new[](uint64 n) {
    return mem_alloc(n);
}


void operator delete(void *p) noexcept {
    mem_free(p);
}

void operator delete[](void *p) noexcept {
    mem_free(p);
}


Thread::Thread(void (*body)(void *), void *arg) {
    thread_create(&myHandle, body, arg);
}

Thread::~Thread() {
//    delete myHandle;
}

int Thread::start() {
    thread_start(&myHandle);
    return 0;
}

void Thread::dispatch() {
    thread_dispatch();
}

Thread::Thread() {
    thread_create_dont_start(&myHandle, &runWrapper, this);
}

void Thread::run() {
    //pass
}

int Thread::getID() {
    return getThreadId(&myHandle);
}

Semaphore::Semaphore(unsigned int init) {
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

int Semaphore::tryWait() {
    return sem_trywait(myHandle);
}

void Console::putc(char c) {
   ::putc(c);
}

char Console::getc() {
    return ::getc();
}
