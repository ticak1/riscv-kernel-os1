#pragma once

#include "../lib/hw.h"
#include "scheduler.hpp"
#include "MemoryAllocator.hpp"


class TCB
{
public:

    ~TCB() { delete[] stack; }

    bool isFinished() const { return finished; }

    void setFinished(bool value) { finished = value; }

    bool isBlocked() const { return blocked; }

    void setBlocked(bool value) { blocked = value; }

    void start() { Scheduler::put(this); }

    using Body = void (*)(void*);

    static TCB *createThread(Body body, void* arg, uint64* stack_space);

    static TCB *createThreadAndDontStart(Body body, void* arg, uint64* stack_space);

    static void yield();

    static void dispatch();

    static TCB *running;

    static void thread_start(TCB* thread);

    static int get_id(TCB* thread);

    void* operator new(size_t size) { return MemoryAllocator::mem_alloc(size); }

    void* operator new[](size_t size) { return MemoryAllocator::mem_alloc(size); }

    void operator delete(void* ptr) { MemoryAllocator::mem_free(ptr); }

    void operator delete[](void* ptr) { MemoryAllocator::mem_free(ptr); }


    friend class Riscv;

private:

    TCB(Body body, void* arg, uint64* stack_space);

    struct Context
    {
        uint64 ra;
        uint64 sp;
    };

    Body body;
    uint64 *stack;
    Context context;
    bool finished;
    void* arg;
    bool blocked;
    int id;

    static int ID_const;


    static void threadWrapper();

    static void contextSwitch(Context *oldContext, Context *runningContext);

    static uint64 constexpr STACK_SIZE = DEFAULT_STACK_SIZE;

    friend class Riscv;

};

