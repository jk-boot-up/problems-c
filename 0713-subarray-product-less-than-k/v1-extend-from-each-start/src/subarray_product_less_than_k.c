#include "subarray_product_less_than_k.h"

int num_subarray_product_less_than_k(const int *nums, int n, int k) {
    int count = 0;
    for (int start = 0; start < n; start++) {
        long long product = 1;
        for (int end = start; end < n; end++) {
            product *= nums[end];
            if (product >= k) break;
            count++;
        }
    }
    return count;
}
