//// h
/* Returns how many of the n heights (1 to 100) are not at the place they have in the sorted row. */
int height_checker(const int *heights, int n);
//// v1
int height_checker(const int *heights, int n) {
    int *expected = copy_ints(heights, n), wrong = 0;
    sort_ints(expected, n);
    for (int i = 0; i < n; i++) wrong += heights[i] != expected[i];
    free(expected);
    return wrong;
}
//// v2
int height_checker(const int *heights, int n) {
    int count[101] = {0}, wrong = 0, expected = 0;
    for (int i = 0; i < n; i++) count[heights[i]]++;
    for (int i = 0; i < n; i++) {
        while (count[expected] == 0) expected++;
        wrong += heights[i] != expected;
        count[expected]--;
    }
    return wrong;
}
//// test
TEST(examples) {
    CHECK_INT(3, height_checker(INTS(1, 1, 4, 2, 1, 3)));
    CHECK_INT(5, height_checker(INTS(5, 1, 2, 3, 4)));
    CHECK_INT(0, height_checker(INTS(1, 2, 3, 4, 5)));
}
