//// h
/* Returns how many of the numbers (1 to 100) have a value that occurs most often. */
int max_frequency_elements(const int *nums, int n);
//// v1
int max_frequency_elements(const int *nums, int n) {
    HashMap count = {0};
    int most = 0, total = 0;
    for (int i = 0; i < n; i++) ++*map_at(&count, nums[i]);
    for (MapEntry *e = NULL; (e = map_next(&count, e));) most = imax(most, (int)e->value);
    for (MapEntry *e = NULL; (e = map_next(&count, e));) {
        if (e->value == most) total += most;
    }
    map_free(&count);
    return total;
}
//// v2
int max_frequency_elements(const int *nums, int n) {
    int count[101] = {0}, most = 0, total = 0;
    for (int i = 0; i < n; i++) {
        int c = ++count[nums[i]];
        if (c > most) most = total = c;
        else if (c == most) total += c;
    }
    return total;
}
//// test
TEST(examples) {
    CHECK_INT(4, max_frequency_elements(INTS(1, 2, 2, 3, 1, 4)));
    CHECK_INT(5, max_frequency_elements(INTS(1, 2, 3, 4, 5)));
    CHECK_INT(3, max_frequency_elements(INTS(7, 7, 7, 1)));
}
