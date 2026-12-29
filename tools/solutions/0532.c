//// h
/* Returns the number of different pairs of values, from two different indices, whose difference is k >= 0. */
int find_pairs(const int *nums, int n, int k);
//// v1
int find_pairs(const int *nums, int n, int k) {
    int *a = copy_ints(nums, n), pairs = 0;
    sort_ints(a, n);
    for (int l = 0, r = 1; r < n;) {
        if (l == r || a[r] - a[l] < k) {
            r++;
        } else if (a[r] - a[l] > k) {
            l++;
        } else {
            pairs++;
            do l++; while (l < n && a[l] == a[l - 1]);
            r = imax(r, l);
        }
    }
    free(a);
    return pairs;
}
//// v2
int find_pairs(const int *nums, int n, int k) {
    HashMap count = {0};
    int pairs = 0;
    for (int i = 0; i < n; i++) ++*map_at(&count, nums[i]);
    for (MapEntry *e = NULL; (e = map_next(&count, e));) pairs += k == 0 ? e->value > 1 : map_has(&count, e->key + k);
    map_free(&count);
    return pairs;
}
//// test
TEST(examples) {
    CHECK_INT(2, find_pairs(INTS(3, 1, 4, 1, 5), 2));
    CHECK_INT(4, find_pairs(INTS(1, 2, 3, 4, 5), 1));
    CHECK_INT(1, find_pairs(INTS(1, 3, 1, 5, 4), 0));
    CHECK_INT(2, find_pairs(INTS(-1, -3, 1, 1), 2));
}
