#include "rotate_array.h"

#include <stdlib.h>
#include <string.h>

void rotate(int *nums, int n, int k) {
    int *rotated = malloc((size_t)n * sizeof *rotated);
    for (int i = 0; i < n; i++) {
        rotated[(i + k) % n] = nums[i];
    }
    memcpy(nums, rotated, (size_t)n * sizeof *nums);
    free(rotated);
}
