#include "minimize_max_pair_sum.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int min_pair_sum(const int *nums, int n) {
    int max = 0, worst = 0;
    for (int i = 0; i < n; i++) max = imax(max, nums[i]);
    int *count = xcalloc((size_t)max + 1, sizeof *count);
    for (int i = 0; i < n; i++) count[nums[i]]++;
    for (int lo = 0, hi = max; lo <= hi;) {
        if (count[lo] == 0) {
            lo++;
        } else if (count[hi] == 0) {
            hi--;
        } else {
            int pairs = lo == hi ? count[lo] : imin(count[lo], count[hi]);
            worst = imax(worst, lo + hi);
            count[lo] -= pairs;
            if (lo != hi) count[hi] -= pairs;
        }
    }
    free(count);
    return worst;
}
