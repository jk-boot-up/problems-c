#include "gcd_of_array.h"

#include "util.h"

int find_gcd(const int *nums, int n) {
    int min = nums[0], max = nums[0];
    for (int i = 1; i < n; i++) {
        min = imin(min, nums[i]);
        max = imax(max, nums[i]);
    }
    int divisor = min;
    while (min % divisor != 0 || max % divisor != 0) divisor--;
    return divisor;
}
