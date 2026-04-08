#pragma once

#include "../lib/hw.h"
#include "../h/MemoryAllocator.hpp"

#define STOP_EMULATOR (*(volatile unsigned int*)0x100000)

class Riscv
{
public:

    // pop sstatus.spp and sstatus.spie bits (has to be a non inline function)
    static void popSppSpie();

    // push x3..x31 registers onto stack
    static void pushRegisters();

    // pop x3..x31 registers onto stack
    static void popRegisters();

    // read register scause
    static uint64 r_scause();

    // write register scause
    static void w_scause(uint64 scause);

    // read register sepc
    static uint64 r_sepc();

    // write register sepc
    static void w_sepc(uint64 sepc);

    // read register stvec
    static uint64 r_stvec();

    // write register stvec
    static void w_stvec(uint64 stvec);

    // read register stval
    static uint64 r_stval();

    // write register stval
    static void w_stval(uint64 stval);

    enum BitMaskSip
    {
        SIP_SSIP = (1 << 1),
        SIP_STIP = (1 << 5),
        SIP_SEIP = (1 << 9),
    };

    // mask set register sip
    static void ms_sip(uint64 mask);

    // mask clear register sip
    static void mc_sip(uint64 mask);

    // read register sip
    static uint64 r_sip();

    // write register sip
    static void w_sip(uint64 sip);

    enum BitMaskSstatus
    {
        SSTATUS_SIE = (1 << 1),
        SSTATUS_SPIE = (1 << 5),
        SSTATUS_SPP = (1 << 8),
    };

    // mask set register sstatus
    static void ms_sstatus(uint64 mask);

    // mask clear register sstatus
    static void mc_sstatus(uint64 mask);

    // read register sstatus
    static uint64 r_sstatus();

    // write register sstatus
    static void w_sstatus(uint64 sstatus);

    // supervisor trap
    static void supervisorTrap();

    static uint64 constexpr MEM_ALLOC_SYSCALL = 0x01;
    static uint64 constexpr MEM_FREE_SYSCALL = 0x02;
    static uint64 constexpr MEM_GET_FREE_SPACE_SYSCALL = 0x03;
    static uint64 constexpr MEM_GET_LARGEST_FREE_BLOCK = 0x04;
    static uint64 constexpr THREAD_CREATE_SYSCALL = 0x11;
    static uint64 constexpr THREAD_EXIT_SYSCALL = 0x12;
    static uint64 constexpr THREAD_DISPATCH_SYSCALL = 0x13;
    static uint64 constexpr THREAD_CREATE_NO_START_SYSCALL = 0x14;
    static uint64 constexpr THREAD_START_SYSCALL = 0x15;
    static uint64 constexpr SEM_OPEN_SYSCALL = 0x21;
    static uint64 constexpr SEM_CLOSE_SYSCALL = 0x22;
    static uint64 constexpr SEM_WAIT_SYSCALL = 0x23;
    static uint64 constexpr SEM_SIGNAL_SYSCALL = 0x24;
    static uint64 constexpr SEM_TRYWAIT_SYSCALL = 0x26;
    static uint64 constexpr GETC = 0x41;
    static uint64 constexpr PUTC = 0x42;
    static uint64 constexpr userCall = 0x43;
    static uint64 constexpr GET_THREAD_ID = 0x16;

    static void ecall();

    static uint64 r_a0();
    static void w_a0(uint64 a0val);

    static uint64 r_a1();
    static void w_a1(uint64 a1val);

    static uint64 r_a2();
    static void w_a2(uint64 a2val);

    static uint64 r_a3();
    static void w_a3(uint64 a3val);

    static uint64 r_a4();
    static void w_a4(uint64 a4val);

    static uint64 r_a5();
    static void w_a5(uint64 a3val);

    static uint64 r_a6();
    static void w_a6(uint64 a4val);

    static uint64 r_a7();
    static void w_a7(uint64 a4val);

private:

    // supervisor trap handler
    static void handleSupervisorTrap();

};

inline uint64 Riscv::r_scause()
{
    uint64 volatile scause;
    __asm__ volatile ("csrr %[scause], scause" : [scause] "=r"(scause));
    return scause;
}

inline void Riscv::w_scause(uint64 scause)
{
    __asm__ volatile ("csrw scause, %[scause]" : : [scause] "r"(scause));
}

inline uint64 Riscv::r_sepc()
{
    uint64 volatile sepc;
    __asm__ volatile ("csrr %[sepc], sepc" : [sepc] "=r"(sepc));
    return sepc;
}

inline void Riscv::w_sepc(uint64 sepc)
{
    __asm__ volatile ("csrw sepc, %[sepc]" : : [sepc] "r"(sepc));
}

inline uint64 Riscv::r_stvec()
{
    uint64 volatile stvec;
    __asm__ volatile ("csrr %[stvec], stvec" : [stvec] "=r"(stvec));
    return stvec;
}

inline void Riscv::w_stvec(uint64 stvec)
{
    __asm__ volatile ("csrw stvec, %[stvec]" : : [stvec] "r"(stvec));
}

inline uint64 Riscv::r_stval()
{
    uint64 volatile stval;
    __asm__ volatile ("csrr %[stval], stval" : [stval] "=r"(stval));
    return stval;
}

inline void Riscv::w_stval(uint64 stval)
{
    __asm__ volatile ("csrw stval, %[stval]" : : [stval] "r"(stval));
}

inline void Riscv::ms_sip(uint64 mask)
{
    __asm__ volatile ("csrs sip, %[mask]" : : [mask] "r"(mask));
}

inline void Riscv::mc_sip(uint64 mask)
{
    __asm__ volatile ("csrc sip, %[mask]" : : [mask] "r"(mask));
}

inline uint64 Riscv::r_sip()
{
    uint64 volatile sip;
    __asm__ volatile ("csrr %[sip], sip" : [sip] "=r"(sip));
    return sip;
}

inline void Riscv::w_sip(uint64 sip)
{
    __asm__ volatile ("csrw sip, %[sip]" : : [sip] "r"(sip));
}

inline void Riscv::ms_sstatus(uint64 mask)
{
    __asm__ volatile ("csrs sstatus, %[mask]" : : [mask] "r"(mask));
}

inline void Riscv::mc_sstatus(uint64 mask)
{
    __asm__ volatile ("csrc sstatus, %[mask]" : : [mask] "r"(mask));
}

inline uint64 Riscv::r_sstatus()
{
    uint64 volatile sstatus;
    __asm__ volatile ("csrr %[sstatus], sstatus" : [sstatus] "=r"(sstatus));
    return sstatus;
}

inline void Riscv::w_sstatus(uint64 sstatus)
{
    __asm__ volatile ("csrw sstatus, %[sstatus]" : : [sstatus] "r"(sstatus));
}

inline uint64 Riscv::r_a0() {
    uint64 volatile a0val;
    __asm__ volatile("mv %0, a0" : "=r"(a0val));
    return a0val;
}

inline void Riscv::w_a0(uint64 a0val) {
    __asm__ volatile ("mv a0, %0" : : "r"(a0val));
}

inline uint64 Riscv::r_a1() {
    uint64 volatile a1val;
    __asm__ volatile("mv %0, a1" : "=r"(a1val));
    return a1val;
}

inline void Riscv::w_a1(uint64 a1val) {
    __asm__ volatile ("mv a1, %0" : : "r"(a1val));
}

inline uint64 Riscv::r_a2() {
    uint64 volatile a2val;
    __asm__ volatile("mv %0, a2" : "=r"(a2val));
    return a2val;
}

inline void Riscv::w_a2(uint64 a2val) {
    __asm__ volatile ("mv a2, %0" : : "r"(a2val));
}

inline uint64 Riscv::r_a3() {
    uint64 volatile a3val;
    __asm__ volatile("mv %0, a3" : "=r"(a3val));
    return a3val;
}

inline void Riscv::w_a3(uint64 a3val) {
    __asm__ volatile ("mv a3, %0" : : "r"(a3val));
}

inline uint64 Riscv::r_a4() {
    uint64 volatile a4val;
    __asm__ volatile("mv %0, a4" : "=r"(a4val));
    return a4val;
}

inline void Riscv::w_a4(uint64 a4val) {
    __asm__ volatile ("mv a4, %0" : : "r"(a4val));
}

inline uint64 Riscv::r_a5() {
    uint64 volatile a5val;
    __asm__ volatile("mv %0, a5" : "=r"(a5val));
    return a5val;
}

inline void Riscv::w_a5(uint64 a5val) {
    __asm__ volatile ("mv a5, %0" : : "r"(a5val));
}

inline uint64 Riscv::r_a6() {
    uint64 volatile a6val;
    __asm__ volatile("mv %0, a6" : "=r"(a6val));
    return a6val;
}

inline void Riscv::w_a6(uint64 a6val) {
    __asm__ volatile ("mv a6, %0" : : "r"(a6val));
}

inline uint64 Riscv::r_a7() {
    uint64 volatile a7val;
    __asm__ volatile("mv %0, a7" : "=r"(a7val));
    return a7val;
}

inline void Riscv::w_a7(uint64 a7val) {
    __asm__ volatile ("mv a7, %0" : : "r"(a7val));
}

inline void Riscv::ecall() {
    __asm__ volatile("ecall");
}

