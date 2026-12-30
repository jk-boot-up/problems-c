#include "equal_digit_sum.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int maximum_sum(const int *nums, int n) {
    int *sum = xcalloc((size_t)n, sizeof *sum), best = -1;
    for (int i = 0; i < n; i++) {
        for (int rest = nums[i]; rest > 0; rest /= 10) sum[i] += rest % 10;
        for (int j = 0; j < i; j++) {
            if (sum[i] == sum[j]) best = imax(best, nums[i] + nums[j]);
        }
    }
    free(sum);
    return best;
}
