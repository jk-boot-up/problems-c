#include "minimum_score_difference.h"

#include <limits.h>

int minimum_difference(const int *nums, int n, int k) {
    int best = INT_MAX;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int low = nums[i], high = nums[j], inside = 0;
            if (high < low || high - low >= best) continue;
            for (int l = 0; l < n; l++) inside += low <= nums[l] && nums[l] <= high;
            if (inside >= k) best = high - low;
        }
    }
    return best;
}
