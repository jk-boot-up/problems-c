#include "sum_divisible_by_p.h"

int min_subarray(const int *nums, int n, int p) {
    long long total = 0;
    for (int i = 0; i < n; i++) total += nums[i];
    if (total % p == 0) return 0;
    for (int length = 1; length < n; length++) {
        long long part = 0;
        for (int i = 0; i < n; i++) {
            part += nums[i];
            if (i >= length) part -= nums[i - length];
            if (i >= length - 1 && (total - part) % p == 0) return length;
        }
    }
    return -1;
}
