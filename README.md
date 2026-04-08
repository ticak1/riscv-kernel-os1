# RISC-V Kernel Project for Operating Systems 1

This repository contains my coursework project for the Operating Systems 1 course at the School of Electrical Engineering, University of Belgrade. The project implements a small kernel/runtime for the RISC-V architecture with support for dynamic memory allocation, threads, context switching, semaphores, system calls, and console I/O.

## Project Overview

The codebase is organized as a bare-metal RISC-V kernel that runs in QEMU. The implementation includes:

- a custom memory allocator based on free and allocated block lists
- thread control blocks and a simple FIFO scheduler
- synchronous context switching
- supervisor trap handling and a syscall dispatch layer
- a C API for kernel services
- a C++ wrapper API for threads, semaphores, and console access
- semaphore-based synchronization primitives
- console input/output through the provided hardware support library
- test programs for different project levels

## Repository Structure

```text
.
|-- h/            Header files for kernel components
|-- lib/          Provided support libraries and hardware headers
|-- src/          Kernel and syscall implementation
|-- test/         Test programs and test utilities
|-- Makefile      Build, run, and debug commands
|-- kernel.ld     Linker script
`-- LICENSE
```

## Main Components

### Memory allocator

`MemoryAllocator` manages the heap manually using linked lists of free and allocated blocks. Allocation rounds sizes to the block granularity defined by the provided hardware library and attempts to merge neighboring free blocks on deallocation.

### Thread subsystem

Threads are represented by `TCB` objects. Each thread stores its execution context, stack pointer, state flags, argument pointer, and thread ID. Threads can be created either in a ready-to-run state or created first and started later.

### Scheduling and dispatch

The scheduler is implemented as a simple ready queue. Dispatch saves the current thread when appropriate, selects the next runnable thread, and performs a low-level context switch in assembly.

### System calls and trap handling

The kernel uses `ecall`-based system calls. The supervisor trap handler decodes syscall numbers and routes requests for memory management, thread management, semaphores, console operations, privilege transition, and a few utility operations.

### Synchronization

Semaphores support `open`, `close`, `wait`, `signal`, and `trywait`. Blocked threads are stored in a waiting list and returned to the scheduler when unblocked.

### User-facing APIs

Two interfaces are exposed:

- `h/syscall_c.h` for the C API
- `h/syscall_cpp.hpp` for the C++ object-oriented wrapper API

## Build Requirements

To build and run the project, you need:

- a RISC-V cross-toolchain such as `riscv64-unknown-elf-gcc` or a compatible alternative
- `qemu-system-riscv64`
- GNU `make`
- optionally `gdb-multiarch` for debugging

The `Makefile` tries to detect a valid RISC-V toolchain prefix automatically. If that does not work on your machine, pass it manually:

```bash
make TOOLPREFIX=riscv64-unknown-elf-
```

## Build and Run

Build the kernel image:

```bash
make
```

Run the project in QEMU:

```bash
make qemu
```

Run QEMU and wait for a debugger connection:

```bash
make qemu-gdb
```

Clean generated files:

```bash
make clean
```

## Testing

The entry point for interactive testing is `test/userMain.cpp`. After boot, the program asks for a test number and runs the corresponding scenario.

The bundled tests cover:

- C thread API
- C++ thread API
- C semaphore API
- C++ synchronization API
- user/supervisor mode behavior

## Notes

- This is a course project intended for an educational RISC-V environment.
- The `lib/` directory contains provided support files and is part of the expected build setup.
- Generated artifacts such as `build/`, `kernel`, and `kernel.asm` are intentionally ignored through `.gitignore`.

## License

The repository currently includes a `LICENSE` file. Use that file as the authoritative license text for this project.
