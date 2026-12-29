#include "max_consecutive_ones.h"

#include "util.h"

int find_max_consecutive_ones(const int *nums, int n) {
    int run = 0, best = 0;
    for (int i = 0; i < n; i++) {
        run = nums[i] == 1 ? run + 1 : 0;
        best = imax(best, run);
    }
    return best;
}
