#include "equal_gcd_subsequences.h"

static int gcd(int a, int b) { return b == 0 ? a : gcd(b, a % b); }

/* a and b: divisors of both subsequences so far, 0 for an empty one */
static long long count(const int *nums, int n, int a, int b) {
    if (n == 0) return a == b && a > 0;
    return count(nums + 1, n - 1, a, b) + count(nums + 1, n - 1, gcd(a, nums[0]), b)
         + count(nums + 1, n - 1, a, gcd(b, nums[0]));
}

int subsequence_pair_count(const int *nums, int n) { return (int)(count(nums, n, 0, 0) % 1000000007); }
