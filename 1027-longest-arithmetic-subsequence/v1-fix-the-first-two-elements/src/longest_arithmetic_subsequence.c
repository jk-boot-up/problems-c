#include "longest_arithmetic_subsequence.h"

#include "util.h"

int longest_arith_seq_length(const int *nums, int n) {
    int best = 2;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int d = nums[j] - nums[i], expected = nums[j] + d, length = 2;
            for (int k = j + 1; k < n; k++) {
                if (nums[k] != expected) continue;
                expected += d;
                length++;
            }
            best = imax(best, length);
        }
    }
    return best;
}
