#include "kth_largest.h"

#include <stdlib.h>

#include "util.h"

int find_kth_largest(const int *nums, int n, int k) {
    int *a = copy_ints(nums, n);
    sort_ints(a, n);
    int kth = a[n - k];
    free(a);
    return kth;
}
