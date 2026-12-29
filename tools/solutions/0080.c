//// h
/* Keeps each value of the sorted nums at most twice, in place, and returns the new length. */
int remove_duplicates(int *nums, int n);
//// v1
int remove_duplicates(int *nums, int n) {
    HashMap kept = {0}; /* value -> how often it was kept */
    int size = 0;
    for (int i = 0; i < n; i++) {
        long long *count = map_at(&kept, nums[i]);
        if (*count == 2) continue;
        ++*count;
        nums[size++] = nums[i];
    }
    map_free(&kept);
    return size;
}
//// v2
int remove_duplicates(int *nums, int n) {
    int k = 0;
    for (int i = 0; i < n; i++) {
        if (k < 2 || nums[i] != nums[k - 2]) {
            nums[k++] = nums[i];
        }
    }
    return k;
}
//// test
TEST(example1) {
    int nums[] = {1, 1, 1, 2, 2, 3};
    int k = remove_duplicates(nums, 6);
    CHECK_ARR(nums, k, 1, 1, 2, 2, 3);
}

TEST(example2) {
    int nums[] = {0, 0, 1, 1, 1, 1, 2, 3, 3};
    int k = remove_duplicates(nums, 9);
    CHECK_ARR(nums, k, 0, 0, 1, 1, 2, 3, 3);
}

TEST(short_arrays) {
    CHECK_INT(1, remove_duplicates(INTS(1)));
    CHECK_INT(2, remove_duplicates(INTS(1, 1)));
}
