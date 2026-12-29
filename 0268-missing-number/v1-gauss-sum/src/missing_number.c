#include "missing_number.h"

int missing_number(const int *nums, int n) {
    int sum = n * (n + 1) / 2;
    for (int i = 0; i < n; i++) sum -= nums[i];
    return sum;
}
