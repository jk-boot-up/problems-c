//// h
/* Rotates nums to the right by k places, in place. */
void rotate(int *nums, int n, int k);
//// v1
void rotate(int *nums, int n, int k) {
    int *rotated = xmalloc((size_t)n * sizeof *rotated);
    for (int i = 0; i < n; i++) {
        rotated[(i + k) % n] = nums[i];
    }
    memcpy(nums, rotated, (size_t)n * sizeof *nums);
    free(rotated);
}
//// v2
static void reverse(int *a, int lo, int hi) {
    while (lo < hi) {
        swap_int(&a[lo++], &a[hi--]);
    }
}

void rotate(int *nums, int n, int k) {
    k %= n;
    reverse(nums, 0, n - 1);
    reverse(nums, 0, k - 1);
    reverse(nums, k, n - 1);
}
//// test
TEST(example1) {
    int nums[] = {1, 2, 3, 4, 5, 6, 7};
    rotate(nums, 7, 3);
    CHECK_ARR(nums, 7, 5, 6, 7, 1, 2, 3, 4);
}

TEST(example2) {
    int nums[] = {-1, -100, 3, 99};
    rotate(nums, 4, 2);
    CHECK_ARR(nums, 4, 3, 99, -1, -100);
}

TEST(k_larger_than_length) {
    int nums[] = {1, 2};
    rotate(nums, 2, 3);
    CHECK_ARR(nums, 2, 2, 1);
}

TEST(k_zero) {
    int nums[] = {1, 2, 3};
    rotate(nums, 3, 0);
    CHECK_ARR(nums, 3, 1, 2, 3);
}
