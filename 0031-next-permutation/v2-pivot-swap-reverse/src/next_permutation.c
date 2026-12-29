#include "next_permutation.h"

#include "util.h"

void next_permutation(int *nums, int n) {
    int i = n - 2;
    while (i >= 0 && nums[i] >= nums[i + 1]) i--;
    if (i >= 0) {
        int j = n - 1;
        while (nums[j] <= nums[i]) j--;
        swap_int(&nums[i], &nums[j]);
    }
    for (int l = i + 1, r = n - 1; l < r; l++, r--) swap_int(&nums[l], &nums[r]);
}
