#include "super_ugly_number.h"

#include <stdbool.h>

#include "heap.h"

int nth_super_ugly_number(int n, const int *primes, int count) {
    Heap heap = {0};
    heap_push(&heap, 1, 0, 0);
    while (true) {
        long long smallest = heap_pop(&heap).key;
        while (heap.len > 0 && heap_top(&heap).key == smallest) heap_pop(&heap);
        if (--n == 0) {
            heap_free(&heap);
            return (int)smallest;
        }
        for (int i = 0; i < count; i++) heap_push(&heap, smallest * primes[i], 0, 0);
    }
}
