#include "sort_by_bits.h"

#include <stdbool.h>

static bool before(int a, int b) {
    int bits_a = __builtin_popcount((unsigned)a), bits_b = __builtin_popcount((unsigned)b);
    return bits_a != bits_b ? bits_a < bits_b : a < b;
}

void sort_by_bits(int *arr, int n) {
    for (int i = 1; i < n; i++) {
        int x = arr[i], j = i;
        for (; j > 0 && before(x, arr[j - 1]); j--) arr[j] = arr[j - 1];
        arr[j] = x;
    }
}
