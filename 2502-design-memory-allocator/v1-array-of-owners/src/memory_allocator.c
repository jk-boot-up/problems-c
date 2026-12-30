#include "memory_allocator.h"

#include <stdlib.h>

#include "alloc.h"

struct MemoryAllocator {
    int n;
    int owner[]; /* 0 = free */
};

MemoryAllocator *memory_allocator_create(int n) {
    MemoryAllocator *m = xcalloc(1, sizeof *m + (size_t)n * sizeof m->owner[0]);
    m->n = n;
    return m;
}

int memory_allocator_allocate(MemoryAllocator *m, int size, int id) {
    for (int i = 0, run = 0; i < m->n; i++) {
        run = m->owner[i] == 0 ? run + 1 : 0;
        if (run < size) continue;
        int start = i - size + 1;
        for (int k = start; k <= i; k++) m->owner[k] = id;
        return start;
    }
    return -1;
}

int memory_allocator_free_memory(MemoryAllocator *m, int id) {
    int freed = 0;
    for (int i = 0; i < m->n; i++) {
        if (m->owner[i] != id) continue;
        m->owner[i] = 0;
        freed++;
    }
    return freed;
}

void memory_allocator_free(MemoryAllocator *m) { free(m); }
