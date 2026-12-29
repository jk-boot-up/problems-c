#include "minimum_start_value.h"

#include "util.h"

int min_start_value(const int *nums, int n) {
    int sum = 0, low = 0;
    for (int i = 0; i < n; i++) {
        sum += nums[i];
        low = imin(low, sum);
    }
    return 1 - low;
}
