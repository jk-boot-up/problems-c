#include "set_mismatch.h"

void find_error_nums(const int *nums, int n, int out[2]) {
    long long difference = 0, squares = 0;
    for (int i = 0; i < n; i++) {
        long long expected = i + 1, x = nums[i];
        difference += x - expected;
        squares += x * x - expected * expected;
    }
    long long sum = squares / difference;
    out[0] = (int)((sum + difference) / 2);
    out[1] = (int)(sum - out[0]);
}
