#include "nice_pairs.h"

#include <stdlib.h>

#include "alloc.h"

static long long reverse(int x) {
    long long reversed = 0;
    for (; x > 0; x /= 10) reversed = 10 * reversed + x % 10;
    return reversed;
}

int count_nice_pairs(const int *nums, int n) {
    long long *reversed = xmalloc((size_t)n * sizeof *reversed), pairs = 0;
    for (int i = 0; i < n; i++) reversed[i] = reverse(nums[i]);
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) pairs += nums[i] + reversed[j] == nums[j] + reversed[i];
    }
    free(reversed);
    return (int)(pairs % 1000000007);
}
