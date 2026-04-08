
#include "../h/riscv.hpp"
#include "../h/semaphore.hpp"
#include "../lib/console.h"
#include "../test/printing.hpp"



void Riscv::popSppSpie() {
    __asm__ volatile("csrw sepc, ra");
    __asm__ volatile("sret");
}


void Riscv::handleSupervisorTrap() {

    uint64 scause = r_scause();
    if (scause == 0x0000000000000008UL || scause == 0x0000000000000009UL) {

        // interrupt: no; code: environment call from U-mode(8) or S-mode(9)
        uint64 volatile sepc = r_sepc() + 4;
        uint64 volatile sstatus = r_sstatus();

        uint64 oc = r_a0();

        switch(oc) {

            case MEM_ALLOC_SYSCALL: {
                size_t size = r_a1();
                void *ret = MemoryAllocator::mem_alloc(size);
                w_a0((uint64) ret);
                break;
            }
            case MEM_FREE_SYSCALL: {
                uint64 ptr = r_a1();
                uint64 ret = MemoryAllocator::mem_free((void *) ptr);
                w_a0(ret);
                break;
            }
            case MEM_GET_FREE_SPACE_SYSCALL: {
                uint64 ret = MemoryAllocator::get_free_space();
                w_a0(ret);
                break;
            }
            case MEM_GET_LARGEST_FREE_BLOCK: {
                uint64 ret = MemoryAllocator::get_largest_free_block();
                w_a0(ret);
                break;
            }
            case THREAD_CREATE_SYSCALL: {
                TCB** tcb;
                __asm__ volatile("mv %0, a1" : "=r"(tcb));
                TCB::Body body;
                body = (TCB::Body) r_a2();
                void *arg = (void *) r_a6();
                auto stack_space = (uint64*)r_a7();
                *tcb = TCB::createThread(body, arg, stack_space);
                if (*tcb != nullptr) {
                    __asm__ volatile("li a0, 0");
                } else {
                    __asm__ volatile("li a0, -1");
                }
                break;
            }
            case THREAD_EXIT_SYSCALL: {
                TCB::running->setFinished(true);
                TCB::dispatch();
                w_a0(0x00);
                break;
            }
            case THREAD_DISPATCH_SYSCALL: {
                TCB::dispatch();
                break;
            }
            case THREAD_CREATE_NO_START_SYSCALL: {
                TCB** tcb;
                __asm__ volatile("mv %0, a1" : "=r"(tcb));
                TCB::Body body;
                body = (TCB::Body) r_a2();
                void *arg = (void *) r_a6();
                auto stack_space = (uint64*)r_a7();
                *tcb = TCB::createThreadAndDontStart(body, arg, stack_space);
                if (*tcb != nullptr) {
                    __asm__ volatile("li a0, 0");
                } else {
                    __asm__ volatile("li a0, -1");
                }
                break;
            }
            case THREAD_START_SYSCALL: {
                TCB** tcb;
                __asm__ volatile("mv %0, a1" : "=r"(tcb));
                TCB::thread_start(*tcb);
                break;
            }
            case GET_THREAD_ID: {
                TCB** tcb;
                __asm__ volatile("mv %0, a1" : "=r"(tcb));
                uint64 ret = TCB::get_id(*tcb);
                w_a0(ret);
                break;
            }
            case SEM_OPEN_SYSCALL: {
                Sem **handle;
                __asm__ volatile("mv %0, a1" : "=r"(handle));
                uint64 init = r_a2();
                *handle = Sem::open(init);
                if (*handle != nullptr) {
                    __asm__ volatile("li a0, 0");
                } else {
                    __asm__ volatile("li a0, -1");
                }
                break;
            }
            case SEM_CLOSE_SYSCALL: {
                Sem *handle;
                __asm__ volatile("mv %0, a1" : "=r"(handle));
                if (handle == nullptr) {
                    __asm__ volatile("li a0, -2");
                } else {
                    int ret = handle->close();
                    __asm__ volatile ("mv a0, %0" : : "r"(ret));
                }
                break;
            }
            case SEM_WAIT_SYSCALL: {
                Sem *handle;
                __asm__ volatile("mv %0, a1" : "=r"(handle));
                if (handle == nullptr) {
                    __asm__ volatile("li a0, -3");
                } else {
                    int ret = handle->wait();
                    __asm__ volatile ("mv a0, %0" : : "r"(ret));
                }
                break;
            }
            case SEM_SIGNAL_SYSCALL: {
                Sem *handle;
                __asm__ volatile("mv %0, a1" : "=r"(handle));
                if (handle == nullptr) {
                    __asm__ volatile("li a0, -2");
                } else {
                    int ret = handle->signal();
                    __asm__ volatile ("mv a0, %0" : : "r"(ret));
                }
                break;
            }
            case SEM_TRYWAIT_SYSCALL: {
                auto handle = (Sem *) r_a1();
                if (handle == nullptr) {
                    __asm__ volatile("li a0, -2");
                } else {
                    int ret = handle->try_wait();
                    __asm__ volatile ("mv a0, %0" : : "r"(ret));
                }
                break;
            }
            case GETC: {
                uint64 ret = __getc();
                w_a0(ret);
                break;
            }
            case PUTC: {
                char c = (char)r_a1();
                __putc(c);
                break;
            }
            case userCall: {
                sstatus &= ~SSTATUS_SPP;
                w_sstatus(sstatus);
                w_sepc(sepc);
                return;
            }
            default: {
                //printString("wrong operation code\n");
                break;
            }
        }

        __asm__ volatile("sd a0, 80(s0)");

        w_sstatus(sstatus);
        w_sepc(sepc);
    }
    else if (scause == 0x8000000000000001UL) {
        // interrupt: yes; cause code: supervisor software interrupt (CLINT; machine timer interrupt)
        mc_sip(SIP_SSIP);
    }
    else if (scause == 0x8000000000000009UL) {
        // interrupt: yes; cause code: supervisor external interrupt (PLIC; could be keyboard)
        console_handler();
    }
    else {
        printString("ERROR:\n");
        printString("scause:\n");
        printInt(scause);
        //STOP_EMULATOR = 0x5555;
        while(true) {}
    }
}
