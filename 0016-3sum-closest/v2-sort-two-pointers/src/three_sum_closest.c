#include "three_sum_closest.h"

#include <stdlib.h>

#include "util.h"

int three_sum_closest(const int *nums, int n, int target) {
    int *a = copy_ints(nums, n);
    sort_ints(a, n);
    int best = a[0] + a[1] + a[2];
    for (int i = 0; i < n - 2 && best != target; i++) {
        int l = i + 1, r = n - 1;
        while (l < r && best != target) {
            int sum = a[i] + a[l] + a[r];
            if (abs(sum - target) < abs(best - target)) best = sum;
            if (sum < target) l++; else r--;
        }
    }
    free(a);
    return best;
}
