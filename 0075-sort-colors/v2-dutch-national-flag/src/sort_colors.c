#include "sort_colors.h"

#include "util.h"

void sort_colors(int *nums, int n) {
    int lo = 0, i = 0, hi = n - 1;
    while (i <= hi) {
        if (nums[i] == 0) swap_int(&nums[lo++], &nums[i++]);
        else if (nums[i] == 2) swap_int(&nums[i], &nums[hi--]);
        else i++;
    }
}
