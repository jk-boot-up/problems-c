#ifndef MEMORY_ALLOCATOR_H
#define MEMORY_ALLOCATOR_H

/* Manages n units of memory. Release it with memory_allocator_free. */
typedef struct MemoryAllocator MemoryAllocator;

MemoryAllocator *memory_allocator_create(int n);
/* Gives the leftmost free block of this size to the owner id (> 0) and returns its start, or -1 if there is none. */
int memory_allocator_allocate(MemoryAllocator *m, int size, int id);
/* Frees all units of the owner id and returns their number. */
int memory_allocator_free_memory(MemoryAllocator *m, int id);
void memory_allocator_free(MemoryAllocator *m);

#endif
