//// h
/* Manages n units of memory. Release it with memory_allocator_free. */
typedef struct MemoryAllocator MemoryAllocator;

MemoryAllocator *memory_allocator_create(int n);
/* Gives the leftmost free block of this size to the owner id (> 0) and returns its start, or -1 if there is none. */
int memory_allocator_allocate(MemoryAllocator *m, int size, int id);
/* Frees all units of the owner id and returns their number. */
int memory_allocator_free_memory(MemoryAllocator *m, int id);
void memory_allocator_free(MemoryAllocator *m);
//// v1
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
//// v2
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
//// sub
A `TreeMap` holds each free block as `start → length`. => An array holds the start and length of each free block, sorted by start.
**O(b + log b)** — per allocation over `b` free blocks; freeing costs O(log b) per block. => **O(b)** — per allocation over `b` free blocks; freeing searches in O(log b) per block, and `memmove` shifts up to `b` entries.
//// test
TEST(example) {
    MemoryAllocator *m = memory_allocator_create(10);
    CHECK_INT(0, memory_allocator_allocate(m, 1, 1));
    CHECK_INT(1, memory_allocator_allocate(m, 1, 2));
    CHECK_INT(2, memory_allocator_allocate(m, 1, 3));
    CHECK_INT(1, memory_allocator_free_memory(m, 2));
    CHECK_INT(3, memory_allocator_allocate(m, 3, 4));
    CHECK_INT(1, memory_allocator_allocate(m, 1, 1));
    CHECK_INT(6, memory_allocator_allocate(m, 1, 1));
    CHECK_INT(3, memory_allocator_free_memory(m, 1));
    CHECK_INT(-1, memory_allocator_allocate(m, 10, 2));
    CHECK_INT(0, memory_allocator_free_memory(m, 7));
    CHECK_INT(1, memory_allocator_free_memory(m, 3));
    CHECK_INT(3, memory_allocator_free_memory(m, 4));
    CHECK_INT(0, memory_allocator_allocate(m, 10, 9));
    memory_allocator_free(m);
}

TEST(matches_simple_model) {
    enum { N = 31 };
    int model[N] = {0};
    unsigned seed = 5;
    MemoryAllocator *m = memory_allocator_create(N);
    for (int round = 0; round < 2000; round++) {
        seed = seed * 1103515245u + 12345u;
        int id = 1 + (int)(seed / 65536 % 9), size = 1 + (int)(seed / 1048576 % 5), start = -1, freed = 0;
        if (round % 3 < 2) {
            for (int i = 0, run = 0; i < N && start < 0; i++) {
                run = model[i] == 0 ? run + 1 : 0;
                if (run == size) start = i - size + 1;
            }
            for (int i = 0; i < size && start >= 0; i++) model[start + i] = id;
            CHECK_INT(start, memory_allocator_allocate(m, size, id));
        } else {
            for (int i = 0; i < N; i++) {
                if (model[i] != id) continue;
                model[i] = 0;
                freed++;
            }
            CHECK_INT(freed, memory_allocator_free_memory(m, id));
        }
    }
    memory_allocator_free(m);
}
