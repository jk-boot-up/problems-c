#include "sum_of_distances.h"

#include <stdlib.h>
#include <string.h>

#include "hash_map.h"

void distance(const int *nums, int n, long long *out) {
    memset(out, 0, (size_t)n * sizeof *out);
    for (int side = 0; side < 2; side++) {
        HashMap counts = {0}, sums = {0}; /* number of the indices seen with each value, and their sum */
        for (int k = 0; k < n; k++) {
            int i = side == 0 ? k : n - 1 - k;
            long long *count = map_at(&counts, nums[i]), *sum = map_at(&sums, nums[i]);
            out[i] += llabs(*count * i - *sum);
            ++*count;
            *sum += i;
        }
        map_free(&counts);
        map_free(&sums);
    }
}
