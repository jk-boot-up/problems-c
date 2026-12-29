#include "memory_allocator.h"
#include "test.h"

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

int main(void) {
    RUN(example);
    RUN(matches_simple_model);
    return test_failures != 0;
}
