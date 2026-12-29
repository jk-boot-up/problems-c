#include "largest_with_negative.h"

#include <stdlib.h>

#include "util.h"

int find_max_k(const int *nums, int n) {
    int best = -1;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (nums[i] + nums[j] == 0) best = imax(best, abs(nums[i]));
        }
    }
    return best;
}
