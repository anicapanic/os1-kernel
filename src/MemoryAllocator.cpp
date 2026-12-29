#include "../h/MemoryAllocator.hpp"

struct BlockHeader {
    uint64 size; //ukupna velicina ovog bloka u bajtovima, zaglavlje i korisni deo
    BlockHeader* next;
};

static const uint64 HEADER_SIZE=sizeof(BlockHeader);
static const uint64 MIN_BLOCK_SIZE=HEADER_SIZE+8;

static BlockHeader* freeListHead=nullptr;

void MemoryAllocator::initialize() {
    freeListHead=(BlockHeader*)HEAP_START_ADDR;
    freeListHead->size=(uint64)HEAP_END_ADDR-(uint64)HEAP_START_ADDR;
    freeListHead->next=nullptr;
}

void* MemoryAllocator::allocate(size_t sizeBytes) {
    uint64 totalNeeded=sizeBytes+HEADER_SIZE;
    totalNeeded=(totalNeeded+7)&~7ULL;

    BlockHeader* prev=nullptr;
    BlockHeader* curr=freeListHead;

    while (curr!=nullptr) {
        if (curr->size>=totalNeeded) {
            uint64 remaining=curr->size-totalNeeded;

            if (remaining>=MIN_BLOCK_SIZE) {
                BlockHeader* newFree=(BlockHeader*)((uint8*)curr+totalNeeded);
                newFree->size=remaining;
                newFree->next=curr->next;
                curr->size=totalNeeded;

                if (prev==nullptr) freeListHead=newFree;
                else prev->next=newFree;
            }else {
                if (prev==nullptr) freeListHead=curr->next;
                else prev->next=curr->next;
            }

            return (void*)((uint8*)curr+HEADER_SIZE);
        }
        prev=curr;
        curr=curr->next;
    }
    return nullptr;
}

int MemoryAllocator::deallocate(void *ptr) {
    if (ptr==nullptr) return -1;
    BlockHeader* block=(BlockHeader*)((uint8*)ptr-HEADER_SIZE);
    block->next=freeListHead;
    freeListHead=block;
    return 0;
}
