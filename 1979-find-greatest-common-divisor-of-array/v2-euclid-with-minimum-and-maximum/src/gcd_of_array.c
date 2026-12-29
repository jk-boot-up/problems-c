#include "gcd_of_array.h"

#include "util.h"

int find_gcd(const int *nums, int n) {
    int min = nums[0], max = nums[0];
    for (int i = 1; i < n; i++) {
        min = imin(min, nums[i]);
        max = imax(max, nums[i]);
    }
    while (min > 0) {
        int rest = max % min;
        max = min;
        min = rest;
    }
    return max;
}
