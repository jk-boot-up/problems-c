#include "score_below_k.h"

long long count_subarrays(const int *nums, int n, long long k) {
    long long sum = 0, total = 0;
    for (int left = 0, right = 0; right < n; right++) {
        sum += nums[right];
        while (sum * (right - left + 1) >= k) sum -= nums[left++];
        total += right - left + 1;
    }
    return total;
}
