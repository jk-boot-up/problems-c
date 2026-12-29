#include "search_rotated_array_ii.h"

#include <stdbool.h>

bool search(const int *nums, int n, int target) {
    for (int i = 0; i < n; i++) {
        if (nums[i] == target) return true;
    }
    return false;
}
