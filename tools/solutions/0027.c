//// h
/* Removes every val from nums in place and returns how many values are left at the front. */
int remove_element(int *nums, int n, int val);
//// v1
int remove_element(int *nums, int n, int val) {
    int size = n, i = 0;
    while (i < size) {
        if (nums[i] != val) {
            i++;
            continue;
        }
        for (int j = i + 1; j < size; j++) nums[j - 1] = nums[j];
        size--;
    }
    return size;
}
//// v2
int remove_element(int *nums, int n, int val) {
    int k = 0;
    for (int i = 0; i < n; i++) {
        if (nums[i] != val) {
            nums[k++] = nums[i];
        }
    }
    return k;
}
//// test
TEST(example1) {
    int nums[] = {3, 2, 2, 3};
    int k = remove_element(nums, 4, 3);
    CHECK_ARR(nums, k, 2, 2);
}

TEST(example2) {
    int nums[] = {0, 1, 2, 2, 3, 0, 4, 2};
    int k = remove_element(nums, 8, 2);
    sort_ints(nums, k); /* any order is accepted */
    CHECK_ARR(nums, k, 0, 0, 1, 3, 4);
}

TEST(empty_array) {
    int nums[1] = {1};
    CHECK_INT(0, remove_element(nums, 0, 1));
}

TEST(all_removed) {
    CHECK_INT(0, remove_element(INTS(7, 7, 7), 7));
}
