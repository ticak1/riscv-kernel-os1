#pragma once

#include "syscall_c.h"


void* operator new (size_t);

void operator delete(void*) noexcept;


class Thread {

public:

    Thread (void (*body)(void*), void* arg);

    virtual ~Thread ();

    int start ();

    static void dispatch ();

    int getID();


    //static int sleep (time_t) { return 0; }

protected:

    Thread ();

    virtual void run ();

private:

    thread_t myHandle;

    void (*body)(void*);
    void* arg;

    static void runWrapper(void* thread) {
        if(thread != nullptr) {
            ((Thread*)thread)->run();
        }
    }

};


class Semaphore {
public:

    Semaphore (unsigned init = 1);

    virtual ~Semaphore ();

    int wait ();

    int signal ();

    //int timedWait (time_t) { return 0; }

    int tryWait();

private:

    sem_t myHandle;

};

class Console {

public:

    static void putc(char c);

    static char getc();

};
