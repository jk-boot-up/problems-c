#include "next_permutation.h"

#include "util.h"

void next_permutation(int *nums, int n) {
    for (int i = n - 2; i >= 0; i--) {
        int best = -1; /* the smallest later value that is larger than nums[i] */
        for (int j = i + 1; j < n; j++) {
            if (nums[j] > nums[i] && (best < 0 || nums[j] < nums[best])) best = j;
        }
        if (best < 0) continue;
        swap_int(&nums[i], &nums[best]);
        sort_ints(nums + i + 1, n - i - 1);
        return;
    }
    sort_ints(nums, n);
}
