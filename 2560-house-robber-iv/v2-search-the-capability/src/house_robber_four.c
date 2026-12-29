#include "house_robber_four.h"

#include "util.h"

int min_capability(const int *nums, int n, int k) {
    int lo = 1, hi = 0;
    for (int i = 0; i < n; i++) hi = imax(hi, nums[i]);
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2, houses = 0;
        for (int i = 0; i < n; i++) {
            if (nums[i] > mid) continue;
            houses++;
            i++; /* skip the neighbour */
        }
        if (houses >= k) hi = mid; else lo = mid + 1;
    }
    return lo;
}
