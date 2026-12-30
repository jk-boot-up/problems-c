#include "prefix_common_array.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

void find_the_prefix_common_array(const int *A, const int *B, int n, int *out) {
    bool *seen = xcalloc((size_t)n + 1, sizeof *seen);
    int common = 0;
    for (int i = 0; i < n; i++) {
        int both[] = {A[i], B[i]};
        for (int k = 0; k < 2; k++) {
            common += seen[both[k]];
            seen[both[k]] = true;
        }
        out[i] = common;
    }
    free(seen);
}
