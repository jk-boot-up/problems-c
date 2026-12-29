#include "max_k_sum_pairs.h"

#include <stdlib.h>

#include "util.h"

int max_operations(const int *nums, int n, int k) {
    int *a = copy_ints(nums, n);
    sort_ints(a, n);
    int left = 0, right = n - 1, pairs = 0;
    while (left < right) {
        int sum = a[left] + a[right];
        if (sum == k) pairs++;
        if (sum <= k) left++;
        if (sum >= k) right--;
    }
    free(a);
    return pairs;
}
