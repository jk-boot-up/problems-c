//// h
/* Sorts the values 0, 1 and 2 in place. */
void sort_colors(int *nums, int n);
//// v1
void sort_colors(int *nums, int n) {
    int count[3] = {0};
    for (int i = 0; i < n; i++) count[nums[i]]++;
    int i = 0;
    for (int color = 0; color < 3; color++) {
        while (count[color]-- > 0) nums[i++] = color;
    }
}
//// v2
void sort_colors(int *nums, int n) {
    int lo = 0, i = 0, hi = n - 1;
    while (i <= hi) {
        if (nums[i] == 0) swap_int(&nums[lo++], &nums[i++]);
        else if (nums[i] == 2) swap_int(&nums[i], &nums[hi--]);
        else i++;
    }
}
//// test
TEST(examples) {
    int a[] = {2, 0, 2, 1, 1, 0};
    sort_colors(a, 6);
    CHECK_ARR(a, 6, 0, 0, 1, 1, 2, 2);
    int b[] = {2, 0, 1};
    sort_colors(b, 3);
    CHECK_ARR(b, 3, 0, 1, 2);
}
