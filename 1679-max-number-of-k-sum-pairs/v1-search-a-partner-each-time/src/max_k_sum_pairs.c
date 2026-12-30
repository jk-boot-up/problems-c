#include "max_k_sum_pairs.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

int max_operations(const int *nums, int n, int k) {
    bool *used = xcalloc((size_t)n, sizeof *used);
    int pairs = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n && !used[i]; j++) {
            if (used[j] || nums[i] + nums[j] != k) continue;
            used[i] = used[j] = true;
            pairs++;
        }
    }
    free(used);
    return pairs;
}
