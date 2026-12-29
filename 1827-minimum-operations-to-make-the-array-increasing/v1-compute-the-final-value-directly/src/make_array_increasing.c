#include "make_array_increasing.h"

#include <limits.h>

#include "util.h"

int min_operations(const int *nums, int n) {
    int operations = 0, max = INT_MIN; /* largest nums[i] - i so far */
    for (int i = 0; i < n; i++) {
        max = imax(max, nums[i] - i);
        operations += max + i - nums[i];
    }
    return operations;
}
