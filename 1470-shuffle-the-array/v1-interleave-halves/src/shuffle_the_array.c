#include "shuffle_the_array.h"

#include <stdlib.h>

#include "util.h"

void shuffle(int *nums, int n) {
    int *old = copy_ints(nums, 2 * n);
    for (int i = 0; i < n; i++) {
        nums[2 * i] = old[i];
        nums[2 * i + 1] = old[n + i];
    }
    free(old);
}
