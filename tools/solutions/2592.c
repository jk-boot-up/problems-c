//// h
/* Rearranges the numbers. Returns at how many places the new number can be larger than the old one. */
int maximize_greatness(const int *nums, int n);
//// v1
int maximize_greatness(const int *nums, int n) {
    HashMap count = {0};
    int most = 0;
    for (int i = 0; i < n; i++) most = imax(most, (int)++*map_at(&count, nums[i]));
    map_free(&count);
    return n - most;
}
//// v2
int maximize_greatness(const int *nums, int n) {
    int *sorted = copy_ints(nums, n), beaten = 0;
    sort_ints(sorted, n);
    for (int i = 0; i < n; i++) beaten += sorted[i] > sorted[beaten];
    free(sorted);
    return beaten;
}
//// test
TEST(examples) {
    CHECK_INT(4, maximize_greatness(INTS(1, 3, 5, 2, 1, 3, 1)));
    CHECK_INT(3, maximize_greatness(INTS(1, 2, 3, 4)));
    CHECK_INT(0, maximize_greatness(INTS(5, 5, 5)));
}
