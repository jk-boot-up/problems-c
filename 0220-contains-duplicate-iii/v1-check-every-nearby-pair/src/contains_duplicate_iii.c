#include "contains_duplicate_iii.h"

#include <stdbool.h>
#include <stdlib.h>

bool contains_nearby_almost_duplicate(const int *nums, int n, int index_diff, int value_diff) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n && j - i <= index_diff; j++) {
            if (llabs((long long)nums[i] - nums[j]) <= value_diff) return true;
        }
    }
    return false;
}
