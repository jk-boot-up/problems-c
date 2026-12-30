//// h
/* A boat carries at most two people with a total weight up to limit. Returns the fewest boats for all n people. */
int num_rescue_boats(const int *people, int n, int limit);
//// v1
int num_rescue_boats(const int *people, int n, int limit) {
    int *p = copy_ints(people, n), boats = 0;
    sort_ints(p, n);
    for (int l = 0, r = n - 1; l <= r; r--) {
        if (p[l] + p[r] <= limit) l++;
        boats++;
    }
    free(p);
    return boats;
}
//// v2
int num_rescue_boats(const int *people, int n, int limit) {
    int *count = xcalloc((size_t)limit + 1, sizeof *count);
    for (int i = 0; i < n; i++) count[people[i]]++;
    int boats = 0, left = n, light = 1, heavy = limit;
    while (left > 0) {
        while (count[heavy] == 0) heavy--;
        count[heavy]--;
        left--;
        boats++;
        while (left > 0 && count[light] == 0) light++;
        if (left > 0 && light + heavy <= limit) {
            count[light]--;
            left--;
        }
    }
    free(count);
    return boats;
}
//// test
TEST(examples) {
    CHECK_INT(1, num_rescue_boats(INTS(1, 2), 3));
    CHECK_INT(3, num_rescue_boats(INTS(3, 2, 2, 1), 3));
    CHECK_INT(4, num_rescue_boats(INTS(3, 5, 3, 4), 5));
}
