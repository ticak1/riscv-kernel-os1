

#include "../h/MemoryAllocator.hpp"


bool MemoryAllocator::flag = false;
MemoryAllocator::Node* MemoryAllocator::free = nullptr;
MemoryAllocator::Node* MemoryAllocator::allocated = nullptr;

MemoryAllocator::MemoryAllocator() {
    if(!flag) {
        create();
        flag = true;
    }
}

void MemoryAllocator::create() {

    free = (Node*)((char*)HEAP_START_ADDR);
    free->size = (char*)HEAP_END_ADDR - (char*)HEAP_START_ADDR - sizeof(Node);
    free->next = nullptr;
    free->prev = nullptr;
    allocated = nullptr;
}

void* MemoryAllocator::mem_alloc(size_t size) {

    if(!free || size == 0) {
        return nullptr;
    }

    size_t size_adjusted = ((size + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE) * MEM_BLOCK_SIZE;

    Node* blk = free;
    for(; blk != nullptr; blk = blk->next) {
        if(blk->size >= size_adjusted) break;
    }

    if(blk == nullptr) {
        return nullptr;
    }
    else {
        if(blk->size > size_adjusted) {

            Node* nextFree = (Node*)((char*)blk + size_adjusted + sizeof(Node));

            if(blk->prev) {
                blk->prev->next = nextFree;
            }
            else {
                free = nextFree;
            }
            if(blk->next) {
                blk->next->prev = nextFree;
            }

            nextFree->next = blk->next;
            nextFree->prev = blk->prev;
            nextFree->size = blk->size - (size_adjusted + sizeof(Node));

            blk->size = size_adjusted;
        }
        else if(blk->size == size_adjusted) {

            if(blk->prev) {
                blk->prev->next = blk->next;
            }
            else {
                free = blk->next;
            }
            if(blk->next) {
                blk->next->prev = blk->prev;
            }
        }

        if(allocated == nullptr) {
            allocated = blk;
            blk->next = nullptr;
            blk->prev = nullptr;
        }
        else {
            Node* last = allocated;
            for(; last->next != nullptr; last = last->next);
            blk->next = last->next;
            last->next = blk;
            last->next->prev = last;
        }
    }
    return (void*)((char*)blk + sizeof(Node));
}

int MemoryAllocator::mem_free(void *ptr) {

    if(ptr == nullptr || allocated == nullptr) {
        return -1;
    }
    bool isOK = false;
    Node* block = (Node*)((char*)ptr - sizeof(Node));
    for(Node* allocated_block = allocated; allocated_block != nullptr; allocated_block = allocated_block->next) {
        if(allocated_block == block) {
            isOK = true;
        }
    }
    if(!isOK) {
        return -2;
    }
    if((char*)ptr < (char*)HEAP_START_ADDR || (char*)ptr > (char*)HEAP_END_ADDR) {
        return -3;
    }

    if(block == allocated) {
        allocated = block->next;
        if(allocated) {
            allocated->prev = nullptr;
        }
    }
    else {
        if (block->prev) {
            block->prev->next = block->next;
        }
        if (block->next) {
            block->next->prev = block->prev;
        }
    }

    if(free == nullptr) {
        free = block;
        block->next = nullptr;
        block->prev = nullptr;
    }
    else {

        Node* after = free;
        for(;after->next && (char*)block > (char*)after; after = after->next);

        if(after == free && (char*)block < (char*)free) {
            block->next = free;
            block->prev = nullptr;
            free->prev = block;
            free = block;
        }
        else {
            block->prev = after;
            block->next = after->next;
            after->next = block;
            if(block->next) {
                block->next->prev = block;
            }
        }
        try_to_join(after);
        try_to_join(block);
    }
    return 0;
}

void MemoryAllocator::try_to_join(Node *node) {
    if(!node || !node->next) return;
    if(((char*)node + node->size + sizeof(Node)) == (char*)node->next) {
        node->size += node->next->size + sizeof(Node);
        node->next = node->next->next;
        if(node->next) node->next->prev = node;
    }
}

int MemoryAllocator::get_free_space() {
    int total = 0;
    for (Node* curr = free; curr != nullptr; curr = curr->next) {
        total += curr->size;
    }
    return total;
}

int MemoryAllocator::get_largest_free_block() {
    size_t largest = 0;
    for (Node* curr = free; curr != nullptr; curr = curr->next) {
        if (curr->size > largest) {
            largest = curr->size;
        }
    }
    return largest;
}