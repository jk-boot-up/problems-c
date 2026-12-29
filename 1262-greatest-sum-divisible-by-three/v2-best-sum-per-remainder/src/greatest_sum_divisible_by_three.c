#include "greatest_sum_divisible_by_three.h"

#include <limits.h>
#include <string.h>

#include "util.h"

int max_sum_div_three(const int *nums, int n) {
    int best[3] = {0, INT_MIN / 2, INT_MIN / 2}; /* per remainder */
    for (int i = 0; i < n; i++) {
        int next[3];
        memcpy(next, best, sizeof next);
        for (int r = 0; r < 3; r++) {
            int to = (r + nums[i]) % 3;
            next[to] = imax(next[to], best[r] + nums[i]);
        }
        memcpy(best, next, sizeof best);
    }
    return best[0];
}
