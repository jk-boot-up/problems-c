#include "maximum_product_subarray.h"

#include "util.h"

int max_product(const int *nums, int n) {
    int hi = nums[0], lo = nums[0], best = nums[0];
    for (int i = 1; i < n; i++) {
        int x = nums[i];
        if (x < 0) swap_int(&hi, &lo); /* a negative factor turns the largest into the smallest */
        hi = imax(x, hi * x);
        lo = imin(x, lo * x);
        best = imax(best, hi);
    }
    return best;
}
