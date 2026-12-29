//// h
/* nums holds x1 to xn and y1 to yn (1 to 1,000). Changes the order to x1, y1, x2, y2, ... */
void shuffle(int *nums, int n);
//// v1
void shuffle(int *nums, int n) {
    int *old = copy_ints(nums, 2 * n);
    for (int i = 0; i < n; i++) {
        nums[2 * i] = old[i];
        nums[2 * i + 1] = old[n + i];
    }
    free(old);
}
//// v2
void shuffle(int *nums, int n) {
    for (int i = 0; i < n; i++) nums[i] |= nums[i + n] << 10; /* 10 bits for each number */
    for (int i = n - 1; i >= 0; i--) {
        int pair = nums[i];
        nums[2 * i + 1] = pair >> 10;
        nums[2 * i] = pair & 1023;
    }
}
//// test
TEST(examples) {
    int one[] = {2, 5, 1, 3, 4, 7}, two[] = {1, 2, 3, 4, 4, 3, 2, 1}, three[] = {1, 2};
    shuffle(one, 3);
    CHECK_ARR(one, 6, 2, 3, 5, 4, 1, 7);
    shuffle(two, 4);
    CHECK_ARR(two, 8, 1, 4, 2, 3, 3, 2, 4, 1);
    shuffle(three, 1);
    CHECK_ARR(three, 2, 1, 2);
}
