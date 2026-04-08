#pragma once

#include "../lib/hw.h"

class MemoryAllocator {

public:

    static void* mem_alloc(size_t size);

    static int mem_free(void* ptr);

    static int get_free_space();

    static int get_largest_free_block();

    static MemoryAllocator* getMemory() {
        MemoryAllocator();
        return nullptr;
    }

    static void makeMemory() {
        MemoryAllocator();
    }

private:

    struct Node {
        Node* next;
        Node* prev;
        size_t size;
    };

    static Node* free;
    static Node* allocated;

    static MemoryAllocator* instance;

    static void create();

    static void try_to_join(Node* node);

    ~MemoryAllocator() = default;
    MemoryAllocator();

    static bool flag;

};

