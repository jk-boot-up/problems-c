#include "squares_of_sorted_array.h"

#include <stdlib.h>

void sorted_squares(const int *nums, int n, int *out) {
    for (int l = 0, r = n - 1, k = n - 1; k >= 0; k--) {
        int x = abs(nums[l]) > abs(nums[r]) ? nums[l++] : nums[r--]; /* the largest square is at one of the ends */
        out[k] = x * x;
    }
}
