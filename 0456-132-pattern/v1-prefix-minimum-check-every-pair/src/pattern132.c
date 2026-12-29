#include "pattern132.h"

#include <limits.h>
#include <stdbool.h>

#include "util.h"

bool find132pattern(const int *nums, int n) {
    int min = INT_MAX;
    for (int j = 0; j < n; j++) {
        min = imin(min, nums[j]);
        for (int k = j + 1; k < n; k++) {
            if (min < nums[k] && nums[k] < nums[j]) return true;
        }
    }
    return false;
}
