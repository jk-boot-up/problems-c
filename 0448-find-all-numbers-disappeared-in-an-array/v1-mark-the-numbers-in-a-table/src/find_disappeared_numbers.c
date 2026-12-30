#include "find_disappeared_numbers.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

Vec find_disappeared_numbers(const int *nums, int n) {
    bool *seen = xcalloc((size_t)n + 1, sizeof *seen);
    for (int i = 0; i < n; i++) seen[nums[i]] = true;
    Vec out = {0};
    for (int x = 1; x <= n; x++) {
        if (!seen[x]) vec_push(&out, x);
    }
    free(seen);
    return out;
}
