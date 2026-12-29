#include "monotonic_array.h"

#include <stdbool.h>

bool is_monotonic(const int *nums, int n) {
    bool rises = false, falls = false;
    for (int i = 1; i < n; i++) {
        rises |= nums[i] > nums[i - 1];
        falls |= nums[i] < nums[i - 1];
    }
    return !(rises && falls);
}
