#include "equal_elements_by_steps.h"

#include <stdlib.h>

#include "util.h"

/* Changes the order of the numbers and returns the one that belongs to index k in sorted order. */
static int quickselect(int *a, int n, int k) {
    int lo = 0, hi = n - 1;
    while (lo < hi) {
        int pivot = a[lo + rand() % (hi - lo + 1)], less = lo, more = hi;
        for (int i = lo; i <= more;) {
            if (a[i] < pivot) swap_int(&a[i++], &a[less++]);
            else if (a[i] > pivot) swap_int(&a[i], &a[more--]);
            else i++;
        }
        if (k < less) hi = less - 1;
        else if (k > more) lo = more + 1;
        else break;
    }
    return a[k];
}

int min_moves2(const int *nums, int n) {
    int *copy = copy_ints(nums, n), median = quickselect(copy, n, n / 2);
    long long moves = 0;
    for (int i = 0; i < n; i++) moves += llabs((long long)nums[i] - median);
    free(copy);
    return (int)moves;
}
