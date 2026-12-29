#include "special_array.h"

#include <stdbool.h>

bool is_array_special(const int *nums, int n) {
    for (int i = 1; i < n; i++) {
        if (nums[i] % 2 == nums[i - 1] % 2) return false;
    }
    return true;
}
