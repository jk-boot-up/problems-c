#include "largest_at_least_twice.h"

int dominant_index(const int *nums, int n) {
    int best = -1, second = -1, index = -1;
    for (int i = 0; i < n; i++) {
        if (nums[i] > best) {
            second = best;
            best = nums[i];
            index = i;
        } else if (nums[i] > second) {
            second = nums[i];
        }
    }
    return best >= 2 * second ? index : -1;
}
