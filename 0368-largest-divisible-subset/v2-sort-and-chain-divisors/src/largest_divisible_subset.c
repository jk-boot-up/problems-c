#include "largest_divisible_subset.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

Vec largest_divisible_subset(const int *nums, int n) {
    int *sorted = copy_ints(nums, n), last = 0;
    int *size = xcalloc((size_t)n, sizeof *size), *before = xmalloc((size_t)n * sizeof *before); /* the chain up to each number */
    sort_ints(sorted, n);
    for (int i = 0; i < n; i++) {
        before[i] = -1;
        for (int j = 0; j < i; j++) {
            if (sorted[i] % sorted[j] != 0 || size[j] + 1 <= size[i]) continue;
            size[i] = size[j] + 1;
            before[i] = j;
        }
        if (size[i] > size[last]) last = i;
    }
    Vec out = {0};
    for (int i = last; i >= 0; i = before[i]) vec_push(&out, sorted[i]);
    free(sorted);
    free(size);
    free(before);
    return out;
}
