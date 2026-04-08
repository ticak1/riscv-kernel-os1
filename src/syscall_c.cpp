#include "../h/syscall_c.h"


void* mem_alloc(size_t size) {

    size_t num = ((size + MEM_BLOCK_SIZE) - 1 ) / MEM_BLOCK_SIZE;
    size_t size_in_blocks = num * MEM_BLOCK_SIZE;

    Riscv::w_a1(size_in_blocks);
    Riscv::w_a0(Riscv::MEM_ALLOC_SYSCALL);

    Riscv::ecall();

    void* result = (void*)Riscv::r_a0();
    return result;
}

int mem_free(void* ptr) {

    Riscv::w_a1((uint64)ptr);
    Riscv::w_a0(Riscv::MEM_FREE_SYSCALL);

    Riscv::ecall();

    int result;
     __asm__ volatile("mv %0, a0" : "=r"(result));
    return result;
}


size_t mem_get_free_space() {

    Riscv::w_a0(Riscv::MEM_GET_FREE_SPACE_SYSCALL);

    Riscv::ecall();

    int result;
    __asm__ volatile("mv %0, a0" : "=r"(result));
    return result;

}

size_t mem_get_largest_free_block() {

    Riscv::w_a0(Riscv::MEM_GET_LARGEST_FREE_BLOCK);

    Riscv::ecall();

    int result;
    __asm__ volatile("mv %0, a0" : "=r"(result));
    return result;

}



int thread_create (thread_t* handle, void(*start_routine)(void*), void* arg) {

    auto* stack_space = (uint64*)mem_alloc(DEFAULT_STACK_SIZE*sizeof(uint64));
    if(!stack_space) {
        return -1;
    }

    Riscv::w_a7((uint64)stack_space);
    Riscv::w_a6((uint64)arg);
    Riscv::w_a2((uint64)start_routine);
    Riscv::w_a1((uint64)handle);
    Riscv::w_a0(Riscv::THREAD_CREATE_SYSCALL);

    Riscv::ecall();

    int result;
    __asm__ volatile("mv %0, a0" : "=r"(result));
    return result;
}

int thread_create_dont_start (thread_t* handle, void(*start_routine)(void*), void* arg) {

    auto* stack_space = (uint64*)mem_alloc(DEFAULT_STACK_SIZE*sizeof(uint64));
    if(!stack_space) {
        return -1;
    }

    Riscv::w_a7((uint64)stack_space);
    Riscv::w_a6((uint64)arg);
    Riscv::w_a2((uint64)start_routine);
    Riscv::w_a1((uint64)handle);
    Riscv::w_a0(Riscv::THREAD_CREATE_NO_START_SYSCALL);

    Riscv::ecall();

    int result;
    __asm__ volatile("mv %0, a0" : "=r"(result));
    return result;
}

int thread_exit () {
    Riscv::w_a0(Riscv::THREAD_EXIT_SYSCALL);

    Riscv::ecall();

    int result;
    __asm__ volatile("mv %0, a0" : "=r"(result));
    return result;
}

void thread_dispatch () {

    Riscv::w_a0(Riscv::THREAD_DISPATCH_SYSCALL);
    Riscv::ecall();
}

void thread_start(thread_t* handle) {

    Riscv::w_a1((uint64)handle);
    Riscv::w_a0(Riscv::THREAD_START_SYSCALL);

    Riscv::ecall();
}


int sem_open (sem_t* handle, unsigned init) {

    Riscv::w_a2((uint64)init);
    Riscv::w_a1((uint64)handle);
    Riscv::w_a0(Riscv::SEM_OPEN_SYSCALL);

    Riscv::ecall();

    int result;
    __asm__ volatile("mv %0, a0" : "=r"(result));
    return result;
}

int sem_close (sem_t handle) {

    Riscv::w_a1((uint64)handle);
    Riscv::w_a0(Riscv::SEM_CLOSE_SYSCALL);

    Riscv::ecall();

    int result;
    __asm__ volatile("mv %0, a0" : "=r"(result));
    return result;
}

int sem_wait (sem_t id) {

    Riscv::w_a1((uint64)id);
    Riscv::w_a0(Riscv::SEM_WAIT_SYSCALL);

    Riscv::ecall();

    int result;
    __asm__ volatile("mv %0, a0" : "=r"(result));
    return result;
}


int sem_signal (sem_t id) {

    Riscv::w_a1((uint64)id);
    Riscv::w_a0(Riscv::SEM_SIGNAL_SYSCALL);

    Riscv::ecall();

    int result;
    __asm__ volatile("mv %0, a0" : "=r"(result));
    return result;

}


int sem_trywait(sem_t id) {

    Riscv::w_a1((uint64)id);
    Riscv::w_a0(Riscv::SEM_TRYWAIT_SYSCALL);

    Riscv::ecall();

    int result;
    __asm__ volatile("mv %0, a0" : "=r"(result));
    return result;
}

char getc() {

    Riscv::w_a0(Riscv::GETC);

    Riscv::ecall();

    char result;
    __asm__ volatile("mv %0, a0" : "=r"(result));
    return result;
}

void putc(char c) {

    Riscv::w_a1((uint64)c);
    Riscv::w_a0(Riscv::PUTC);

    Riscv::ecall();
}


void userCall() {

    Riscv::w_a0(Riscv::userCall);

    Riscv::ecall();
}

void stop_emulator() {
    STOP_EMULATOR = 0x5555;
}

int getThreadId(thread_t* handle) {

    Riscv::w_a1((uint64)handle);
    Riscv::w_a0(Riscv::GET_THREAD_ID);

    Riscv::ecall();

    int result;
    __asm__ volatile("mv %0, a0" : "=r"(result));
    return result;
}