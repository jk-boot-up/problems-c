#include "squares_of_sorted_array.h"

#include "util.h"

void sorted_squares(const int *nums, int n, int *out) {
    for (int i = 0; i < n; i++) out[i] = nums[i] * nums[i];
    sort_ints(out, n);
}
