#include "contains_duplicate_ii.h"

#include <stdbool.h>

bool contains_nearby_duplicate(const int *nums, int n, int k) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j <= i + k && j < n; j++) {
            if (nums[i] == nums[j]) return true;
        }
    }
    return false;
}
