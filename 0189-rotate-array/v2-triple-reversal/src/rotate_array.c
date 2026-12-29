#include "rotate_array.h"

#include "util.h"

static void reverse(int *a, int lo, int hi) {
    while (lo < hi) {
        swap_int(&a[lo++], &a[hi--]);
    }
}

void rotate(int *nums, int n, int k) {
    k %= n;
    reverse(nums, 0, n - 1);
    reverse(nums, 0, k - 1);
    reverse(nums, k, n - 1);
}
