#include "maximum_width_ramp.h"

int max_width_ramp(const int *nums, int n) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        for (int j = n - 1; j - i > best; j--) {
            if (nums[i] <= nums[j]) best = j - i;
        }
    }
    return best;
}
