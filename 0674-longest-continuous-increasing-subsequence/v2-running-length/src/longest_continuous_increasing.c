#include "longest_continuous_increasing.h"

#include "util.h"

int find_length_of_lcis(const int *nums, int n) {
    int run = 1, best = 1;
    for (int i = 1; i < n; i++) {
        run = nums[i] > nums[i - 1] ? run + 1 : 1;
        best = imax(best, run);
    }
    return best;
}
