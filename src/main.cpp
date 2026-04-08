#include "../test/printing.hpp"
#include "../h/syscall_cpp.hpp"

extern void userMain();


int main() {

    MemoryAllocator::makeMemory();

    Riscv::w_stvec((uint64) &Riscv::supervisorTrap);
    Riscv::ms_sstatus(Riscv::SSTATUS_SIE);

    TCB* mainThread;
    thread_create(&mainThread, nullptr, nullptr);
    TCB::running = mainThread;

    userCall();
    

    userMain();

    stop_emulator();

    return 0;
}

