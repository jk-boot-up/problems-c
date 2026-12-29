#include "sliding_window_maximum.h"

#include "util.h"
#include "vec.h"

Vec max_sliding_window(const int *nums, int n, int k) {
    Vec out = {0};
    for (int start = 0; start + k <= n; start++) {
        int best = nums[start];
        for (int i = start + 1; i < start + k; i++) best = imax(best, nums[i]);
        vec_push(&out, best);
    }
    return out;
}
