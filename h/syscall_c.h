#pragma once

#include "../h/riscv.hpp"
#include "../lib/hw.h"
#include "../h/semaphore.hpp"

typedef TCB* thread_t;

void* mem_alloc(size_t size);

int mem_free(void* ptr);

size_t mem_get_free_space();

size_t mem_get_largest_free_block();


int thread_create (thread_t* handle, void(*start_routine)(void*), void* arg);

int thread_create_dont_start (thread_t* handle, void(*start_routine)(void*), void* arg);

void thread_start(thread_t* handle);

int thread_exit ();

void thread_dispatch ();

int getThreadId(thread_t* handle);

typedef Sem* sem_t;

int sem_open (sem_t* handle, unsigned init);

int sem_close (sem_t handle);

int sem_wait (sem_t id);

int sem_signal (sem_t id);

int sem_trywait(sem_t id);

const int EOF = -1;
char getc();
void putc(char c);

void userCall();

void stop_emulator();
