#include "maximum_product_subarray.h"

#include "util.h"

int max_product(const int *nums, int n) {
    int best = nums[0];
    for (int start = 0; start < n; start++) {
        int product = 1;
        for (int end = start; end < n; end++) {
            product *= nums[end];
            best = imax(best, product);
        }
    }
    return best;
}
