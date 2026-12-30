#include "set_mismatch.h"

#include <stdlib.h>

#include "alloc.h"

void find_error_nums(const int *nums, int n, int out[2]) {
    int *count = xcalloc((size_t)n + 1, sizeof *count);
    for (int i = 0; i < n; i++) count[nums[i]]++;
    for (int x = 1; x <= n; x++) {
        if (count[x] == 2) out[0] = x;
        if (count[x] == 0) out[1] = x;
    }
    free(count);
}
