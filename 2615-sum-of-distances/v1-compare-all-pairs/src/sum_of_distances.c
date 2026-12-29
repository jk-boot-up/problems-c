#include "sum_of_distances.h"

#include <stdlib.h>
#include <string.h>

void distance(const int *nums, int n, long long *out) {
    memset(out, 0, (size_t)n * sizeof *out);
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (nums[i] != nums[j]) continue;
            out[i] += j - i;
            out[j] += j - i;
        }
    }
}
