#include "split_same_average.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

bool split_array_same_average(const int *nums, int n) {
    int total = 0;
    for (int i = 0; i < n; i++) total += nums[i];
    unsigned *sizes = xcalloc((size_t)total + 1, sizeof *sizes); /* bit k: k elements can have this sum */
    sizes[0] = 1;
    for (int i = 0; i < n; i++) {
        for (int s = total; s >= nums[i]; s--) sizes[s] |= sizes[s - nums[i]] << 1;
    }
    bool found = false;
    for (int k = 1; k < n && !found; k++) found = total * k % n == 0 && (sizes[total * k / n] >> k & 1) == 1;
    free(sizes);
    return found;
}
