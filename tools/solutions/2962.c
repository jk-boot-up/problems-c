//// h
/* Returns the number of contiguous parts that contain the largest number of the whole array at least k >= 1 times. */
long long count_subarrays(const int *nums, int n, int k);
//// v1
long long count_subarrays(const int *nums, int n, int k) {
    int max = 0;
    for (int i = 0; i < n; i++) max = imax(max, nums[i]);
    Vec positions = {0};
    long long total = 0;
    for (int i = 0; i < n; i++) {
        if (nums[i] == max) vec_push(&positions, i);
        if (positions.len >= k) total += positions.data[positions.len - k] + 1;
    }
    vec_free(&positions);
    return total;
}
//// v2
long long count_subarrays(const int *nums, int n, int k) {
    int max = 0, inside = 0, from = 0;
    for (int i = 0; i < n; i++) max = imax(max, nums[i]);
    long long total = 0;
    for (int i = 0; i < n; i++) {
        inside += nums[i] == max;
        while (inside == k) inside -= nums[from++] == max;
        total += from;
    }
    return total;
}
//// test
TEST(examples) {
    CHECK_INT(6, count_subarrays(INTS(1, 3, 2, 3, 3), 2));
    CHECK_INT(0, count_subarrays(INTS(1, 4, 2, 1), 3));
    CHECK_INT(6, count_subarrays(INTS(5, 5, 5), 1));
}
