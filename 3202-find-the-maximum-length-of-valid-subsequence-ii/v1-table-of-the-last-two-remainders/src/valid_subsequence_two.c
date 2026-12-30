#include "valid_subsequence_two.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int maximum_length(const int *nums, int n, int k) {
    int (*length)[k] = xcalloc((size_t)k, sizeof *length), longest = 0; /* by the last two remainders */
    for (int i = 0; i < n; i++) {
        int x = nums[i] % k;
        for (int a = 0; a < k; a++) {
            length[a][x] = length[x][a] + 1;
            longest = imax(longest, length[a][x]);
        }
    }
    free(length);
    return longest;
}
