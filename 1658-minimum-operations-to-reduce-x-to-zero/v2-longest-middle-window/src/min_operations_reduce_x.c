#include "min_operations_reduce_x.h"

#include "util.h"

int min_operations(const int *nums, int n, int x) {
    long long need = -(long long)x, sum = 0; /* need = sum of the numbers that stay */
    for (int i = 0; i < n; i++) need += nums[i];
    if (need < 0) return -1;
    int best = need == 0 ? 0 : -1, lo = 0;
    for (int hi = 0; hi < n; hi++) {
        sum += nums[hi];
        while (sum > need) sum -= nums[lo++];
        if (sum == need) best = imax(best, hi - lo + 1);
    }
    return best < 0 ? -1 : n - best;
}
