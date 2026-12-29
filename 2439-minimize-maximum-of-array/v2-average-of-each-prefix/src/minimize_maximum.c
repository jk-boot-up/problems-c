#include "minimize_maximum.h"

#include "util.h"

int minimize_array_value(const int *nums, int n) {
    long long sum = 0, best = 0;
    for (int i = 0; i < n; i++) {
        sum += nums[i];
        best = lmax(best, (sum + i) / (i + 1));
    }
    return (int)best;
}
