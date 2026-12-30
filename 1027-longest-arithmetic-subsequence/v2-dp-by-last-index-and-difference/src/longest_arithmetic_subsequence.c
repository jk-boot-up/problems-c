#include "longest_arithmetic_subsequence.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int longest_arith_seq_length(const int *nums, int n) {
    int (*steps)[1001] = xcalloc((size_t)n, sizeof *steps), best = 0; /* steps[i][d + 500]: length minus 1 */
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            int d = nums[i] - nums[j] + 500;
            steps[i][d] = imax(steps[i][d], steps[j][d] + 1);
            best = imax(best, steps[i][d]);
        }
    }
    free(steps);
    return best + 1;
}
