#include "almost_missing.h"

int largest_integer(const int *nums, int n, int k) {
    int windows[51] = {0}, last[51] = {0}; /* number of windows, and the last one that was counted, from 1 on */
    for (int start = 0; start + k <= n; start++) {
        for (int i = start; i < start + k; i++) {
            if (last[nums[i]] == start + 1) continue;
            last[nums[i]] = start + 1;
            windows[nums[i]]++;
        }
    }
    int best = 50;
    while (best >= 0 && windows[best] != 1) best--;
    return best;
}
