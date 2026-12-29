#include "closest_to_zero.h"

#include <stdlib.h>

int find_closest_number(const int *nums, int n) {
    int best = nums[0];
    for (int i = 1; i < n; i++) {
        int a = abs(nums[i]), b = abs(best);
        if (a < b || (a == b && nums[i] > best)) best = nums[i];
    }
    return best;
}
