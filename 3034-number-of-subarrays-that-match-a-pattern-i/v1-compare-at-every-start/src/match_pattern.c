#include "match_pattern.h"

#include "util.h"

int count_matching_subarrays(const int *nums, int n, const int *pattern, int m) {
    int count = 0;
    for (int i = 0; i + m < n; i++) {
        int k = 0;
        while (k < m && cmp_int(&nums[i + k + 1], &nums[i + k]) == pattern[k]) k++;
        count += k == m;
    }
    return count;
}
