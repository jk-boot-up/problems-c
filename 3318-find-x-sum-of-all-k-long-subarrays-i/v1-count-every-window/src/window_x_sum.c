#include "window_x_sum.h"

void find_x_sum(const int *nums, int n, int k, int x, int *out) {
    for (int start = 0; start + k <= n; start++) {
        int count[51] = {0};
        for (int i = start; i < start + k; i++) count[nums[i]]++;
        out[start] = 0;
        for (int taken = 0; taken < x; taken++) {
            int best = 0;
            for (int v = 1; v <= 50; v++) {
                if (count[v] >= count[best]) best = v;
            }
            out[start] += count[best] * best;
            count[best] = 0;
        }
    }
}
