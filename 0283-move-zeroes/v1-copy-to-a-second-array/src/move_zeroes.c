#include "move_zeroes.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"

void move_zeroes(int *nums, int n) {
    int *result = xcalloc((size_t)n, sizeof *result);
    int k = 0;
    for (int i = 0; i < n; i++) {
        if (nums[i] != 0) result[k++] = nums[i];
    }
    memcpy(nums, result, (size_t)n * sizeof *nums);
    free(result);
}
