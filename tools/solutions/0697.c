//// h
/* Returns the length of the shortest contiguous part in which some number occurs as often as the most frequent one overall. */
int find_shortest_sub_array(const int *nums, int n);
//// v1
int find_shortest_sub_array(const int *nums, int n) {
    HashMap all = {0};
    int degree = 0, best = n;
    for (int i = 0; i < n; i++) degree = imax(degree, (int)++*map_at(&all, nums[i]));
    map_free(&all);
    for (int i = 0; i < n; i++) {
        HashMap count = {0};
        for (int j = i; j < n; j++) {
            if (++*map_at(&count, nums[j]) < degree) continue;
            best = imin(best, j - i + 1);
            break;
        }
        map_free(&count);
    }
    return best;
}
//// v2
int find_shortest_sub_array(const int *nums, int n) {
    HashMap first = {0}, count = {0}; /* first index and number of copies */
    int degree = 0, best = 0;
    for (int i = 0; i < n; i++) {
        if (!map_has(&first, nums[i])) map_put(&first, nums[i], i);
        int copies = (int)++*map_at(&count, nums[i]), length = i - (int)map_get(&first, nums[i], 0) + 1;
        if (copies < degree || (copies == degree && length >= best)) continue;
        degree = copies;
        best = length;
    }
    map_free(&first);
    map_free(&count);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(2, find_shortest_sub_array(INTS(1, 2, 2, 3, 1)));
    CHECK_INT(6, find_shortest_sub_array(INTS(1, 2, 2, 3, 1, 4, 2)));
    CHECK_INT(1, find_shortest_sub_array(INTS(7)));
    CHECK_INT(1, find_shortest_sub_array(INTS(1, 2, 3)));
}
