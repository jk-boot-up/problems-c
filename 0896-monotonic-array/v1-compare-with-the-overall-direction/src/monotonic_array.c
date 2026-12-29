#include "monotonic_array.h"

#include <stdbool.h>

#include "util.h"

bool is_monotonic(const int *nums, int n) {
    int direction = cmp_int(&nums[n - 1], &nums[0]);
    for (int i = 1; i < n; i++) {
        int step = cmp_int(&nums[i], &nums[i - 1]);
        if (step != 0 && step != direction) return false;
    }
    return true;
}
