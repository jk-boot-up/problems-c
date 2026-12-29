//// h
/* Returns the number of contiguous parts of the positive numbers whose product is less than k. */
int num_subarray_product_less_than_k(const int *nums, int n, int k);
//// v1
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
//// v2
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
//// test
TEST(examples) {
    CHECK_INT(8, num_subarray_product_less_than_k(INTS(10, 5, 2, 6), 100));
    CHECK_INT(0, num_subarray_product_less_than_k(INTS(1, 2, 3), 0));
    CHECK_INT(0, num_subarray_product_less_than_k(INTS(1, 1, 1), 1));
}
