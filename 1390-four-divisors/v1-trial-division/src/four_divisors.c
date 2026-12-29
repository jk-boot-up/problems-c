#include "four_divisors.h"

int sum_four_divisors(const int *nums, int n) {
    int total = 0;
    for (int i = 0; i < n; i++) {
        int x = nums[i], pairs = 0, sum = 1 + x;
        for (int d = 2; d * d <= x && pairs < 2; d++) {
            if (x % d != 0) continue;
            pairs += d * d == x ? 2 : 1; /* a square root would give an odd number of divisors */
            sum += d + x / d;
        }
        if (pairs == 1) total += sum;
    }
    return total;
}
