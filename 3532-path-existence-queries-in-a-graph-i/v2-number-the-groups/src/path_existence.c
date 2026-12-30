#include "path_existence.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

void path_existence_queries(int n, const int *nums, int max_diff, int (*queries)[2], int q, bool *out) {
    int *group = xcalloc((size_t)n, sizeof *group);
    for (int i = 1; i < n; i++) group[i] = group[i - 1] + (nums[i] - nums[i - 1] > max_diff);
    for (int i = 0; i < q; i++) out[i] = group[queries[i][0]] == group[queries[i][1]];
    free(group);
}
