#include "subarray_product_less_than_k.h"

int num_subarray_product_less_than_k(const int *nums, int n, int k) {
    if (k <= 1) return 0;
    long long product = 1;
    int count = 0, left = 0;
    for (int right = 0; right < n; right++) {
        product *= nums[right];
        while (product >= k) product /= nums[left++];
        count += right - left + 1;
    }
    return count;
}
