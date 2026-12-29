#include "shortest_subarray_at_least_k.h"

#include "util.h"

int shortest_subarray(const int *nums, int n, int k) {
    int best = n + 1;
    for (int i = 0; i < n; i++) {
        long long sum = 0;
        for (int j = i; j < n; j++) {
            sum += nums[j];
            if (sum < k) continue;
            best = imin(best, j - i + 1);
            break;
        }
    }
    return best > n ? -1 : best;
}
