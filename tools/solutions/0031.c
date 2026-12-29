//// h
/* Changes nums to the next larger order of its values, or to the smallest order if there is none. */
void next_permutation(int *nums, int n);
//// v1
void next_permutation(int *nums, int n) {
    for (int i = n - 2; i >= 0; i--) {
        int best = -1; /* the smallest later value that is larger than nums[i] */
        for (int j = i + 1; j < n; j++) {
            if (nums[j] > nums[i] && (best < 0 || nums[j] < nums[best])) best = j;
        }
        if (best < 0) continue;
        swap_int(&nums[i], &nums[best]);
        sort_ints(nums + i + 1, n - i - 1);
        return;
    }
    sort_ints(nums, n);
}
//// v2
void next_permutation(int *nums, int n) {
    int i = n - 2;
    while (i >= 0 && nums[i] >= nums[i + 1]) i--;
    if (i >= 0) {
        int j = n - 1;
        while (nums[j] <= nums[i]) j--;
        swap_int(&nums[i], &nums[j]);
    }
    for (int l = i + 1, r = n - 1; l < r; l++, r--) swap_int(&nums[l], &nums[r]);
}
//// test
TEST(examples) {
    int a[] = {1, 2, 3}, b[] = {3, 2, 1}, c[] = {1, 1, 5};
    next_permutation(a, 3);
    CHECK_ARR(a, 3, 1, 3, 2);
    next_permutation(b, 3);
    CHECK_ARR(b, 3, 1, 2, 3);
    next_permutation(c, 3);
    CHECK_ARR(c, 3, 1, 5, 1);
}

TEST(middle) {
    int a[] = {1, 2, 3, 1};
    next_permutation(a, 4);
    CHECK_ARR(a, 4, 1, 3, 1, 2);
}
