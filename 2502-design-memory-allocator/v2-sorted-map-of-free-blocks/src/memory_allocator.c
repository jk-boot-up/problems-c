#include "memory_allocator.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "hash_map.h"
#include "vec.h"

typedef struct {
    int start, length;
} Block;

struct MemoryAllocator {
    Block *blocks; /* the free blocks, sorted by start; n / 2 + 1 are always enough */
    int size;
    HashMap index_of; /* owner -> index of the list with its blocks */
    Vec2 owned;       /* start and length of each block in turn */
};

static void remove_block(MemoryAllocator *m, int i) {
    memmove(m->blocks + i, m->blocks + i + 1, (size_t)(--m->size - i) * sizeof(Block));
}

/* Inserts a free block and merges it with the free blocks that touch it. */
static void insert_block(MemoryAllocator *m, Block block) {
    int lo = 0, hi = m->size; /* search the first block behind the new one */
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (m->blocks[mid].start < block.start) lo = mid + 1; else hi = mid;
    }
    if (lo < m->size && block.start + block.length == m->blocks[lo].start) {
        block.length += m->blocks[lo].length;
        remove_block(m, lo);
    }
    if (lo > 0 && m->blocks[lo - 1].start + m->blocks[lo - 1].length == block.start) {
        m->blocks[lo - 1].length += block.length;
        return;
    }
    memmove(m->blocks + lo + 1, m->blocks + lo, (size_t)(m->size++ - lo) * sizeof(Block));
    m->blocks[lo] = block;
}

MemoryAllocator *memory_allocator_create(int n) {
    MemoryAllocator *m = xcalloc(1, sizeof *m);
    m->blocks = xmalloc((size_t)(n / 2 + 1) * sizeof(Block));
    m->blocks[m->size++] = (Block){0, n};
    return m;
}

int memory_allocator_allocate(MemoryAllocator *m, int size, int id) {
    int i = 0;
    while (i < m->size && m->blocks[i].length < size) i++;
    if (i == m->size) return -1;
    int start = m->blocks[i].start;
    m->blocks[i].start += size;
    m->blocks[i].length -= size;
    if (m->blocks[i].length == 0) remove_block(m, i);
    if (!map_has(&m->index_of, id)) {
        map_put(&m->index_of, id, m->owned.len);
        vec2_push(&m->owned, (Vec){0});
    }
    Vec *list = &m->owned.data[map_get(&m->index_of, id, 0)];
    vec_push(list, start);
    vec_push(list, size);
    return start;
}

int memory_allocator_free_memory(MemoryAllocator *m, int id) {
    int i = (int)map_get(&m->index_of, id, -1), freed = 0;
    if (i < 0) return 0;
    Vec *list = &m->owned.data[i];
    while (list->len > 0) {
        int length = vec_pop(list), start = vec_pop(list);
        insert_block(m, (Block){start, length});
        freed += length;
    }
    return freed;
}

void memory_allocator_free(MemoryAllocator *m) {
    free(m->blocks);
    map_free(&m->index_of);
    vec2_free(&m->owned);
    free(m);
}
