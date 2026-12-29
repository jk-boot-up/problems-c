#include "good_array.h"

#include <stdbool.h>

static bool divides_all(const int *nums, int n, int d) {
    for (int i = 0; i < n; i++) {
        if (nums[i] % d != 0) return false;
    }
    return true;
}

bool is_good_array(const int *nums, int n) {
    int first = nums[0];
    if (first == 1) return true;
    if (divides_all(nums, n, first)) return false;
    for (int d = 2; (long long)d * d <= first; d++) {
        if (first % d == 0 && (divides_all(nums, n, d) || divides_all(nums, n, first / d))) return false;
    }
    return true;
}
