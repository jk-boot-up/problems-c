#include "smallest_array_by_swapping.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"

void lexicographically_smallest_array(const int *nums, int n, int limit, int *out) {
    memcpy(out, nums, (size_t)n * sizeof *out);
    for (bool changed = true; changed;) {
        changed = false;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (out[i] <= out[j] || out[i] - out[j] > limit) continue;
                swap_int(&out[i], &out[j]);
                changed = true;
            }
        }
    }
}
