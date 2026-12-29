#include "beautiful_towers.h"

#include "util.h"

long long maximum_sum_of_heights(const int *max_heights, int n) {
    long long best = 0;
    for (int peak = 0; peak < n; peak++) {
        long long sum = max_heights[peak];
        for (int i = peak - 1, h = max_heights[peak]; i >= 0; i--) sum += h = imin(h, max_heights[i]);
        for (int i = peak + 1, h = max_heights[peak]; i < n; i++) sum += h = imin(h, max_heights[i]);
        best = lmax(best, sum);
    }
    return best;
}
