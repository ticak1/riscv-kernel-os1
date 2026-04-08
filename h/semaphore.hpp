#pragma once

#include "../h/tcb.hpp"


class Sem {

public:

    explicit Sem  (unsigned init = 1);

    static Sem* open(unsigned init = 1);

    int wait();

    int signal();

    int close();

    int try_wait();

    unsigned value() const { return val; }

    void* operator new(size_t size) { return MemoryAllocator::mem_alloc(size); }
    void* operator new[](size_t size) { return MemoryAllocator::mem_alloc(size); }
    void operator delete(void* ptr) { MemoryAllocator::mem_free(ptr); }
    void operator delete[](void* ptr) { MemoryAllocator::mem_free(ptr); }


private:

    unsigned val;
    bool closed;
    List<TCB> blockedThreads;

};