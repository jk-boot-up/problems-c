//// h
/* The n tiles form a circle. Returns how many groups of k neighbouring tiles have alternating colors. 3 <= k <= n. */
int number_of_alternating_groups(const int *colors, int n, int k);
//// v1
int number_of_alternating_groups(const int *colors, int n, int k) {
    int groups = 0;
    for (int i = 0; i < n; i++) {
        int length = 1;
        while (length < k && colors[(i + length) % n] != colors[(i + length - 1) % n]) length++;
        groups += length == k;
    }
    return groups;
}
//// v2
int number_of_alternating_groups(const int *colors, int n, int k) {
    int run = 1, groups = 0;
    for (int i = 1; i < n + k - 1; i++) {
        run = colors[i % n] != colors[(i - 1) % n] ? run + 1 : 1;
        groups += run >= k; /* a group ends here */
    }
    return groups;
}
//// test
TEST(examples) {
    CHECK_INT(3, number_of_alternating_groups(INTS(0, 1, 0, 1, 0), 3));
    CHECK_INT(2, number_of_alternating_groups(INTS(0, 1, 0, 0, 1, 0, 1), 6));
    CHECK_INT(0, number_of_alternating_groups(INTS(1, 1, 0, 1), 4));
    CHECK_INT(4, number_of_alternating_groups(INTS(0, 1, 0, 1), 3));
}
