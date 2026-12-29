#include "sort_by_bits.h"

#include "util.h"

enum { BASE = 100000 };

void sort_by_bits(int *arr, int n) {
    for (int i = 0; i < n; i++) arr[i] += __builtin_popcount((unsigned)arr[i]) * BASE;
    sort_ints(arr, n);
    for (int i = 0; i < n; i++) arr[i] %= BASE;
}
