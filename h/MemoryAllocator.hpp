#pragma once
#include "../lib/hw.h"

class MemoryAllocator{
public:
    static void initialize();
    static void* allocate(size_t sizeBytes);
    static int deallocate(void* ptr);
};
