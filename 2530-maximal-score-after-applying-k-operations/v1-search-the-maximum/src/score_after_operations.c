#include "score_after_operations.h"

long long max_k_elements(int *nums, int n, int k) {
    long long score = 0;
    while (k-- > 0) {
        int best = 0;
        for (int i = 1; i < n; i++) {
            if (nums[i] > nums[best]) best = i;
        }
        score += nums[best];
        nums[best] = (nums[best] + 2) / 3;
    }
    return score;
}
