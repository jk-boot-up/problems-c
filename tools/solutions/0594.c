//// h
/* Returns the length of the longest subsequence whose maximum is exactly 1 above its minimum, or 0. */
int find_lhs(const int *nums, int n);
//// v1
int find_lhs(const int *nums, int n) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        int same = 0, larger = 0;
        for (int j = 0; j < n; j++) {
            if (nums[j] == nums[i]) same++;
            else if ((long long)nums[j] - 1 == nums[i]) larger++;
        }
        if (larger > 0) best = imax(best, same + larger);
    }
    return best;
}
//// v2
int find_lhs(const int *nums, int n) {
    int *a = copy_ints(nums, n), best = 0;
    sort_ints(a, n);
    for (int left = 0, right = 0; right < n; right++) {
        while ((long long)a[right] - a[left] > 1) left++;
        if (a[right] - a[left] == 1) best = imax(best, right - left + 1);
    }
    free(a);
    return best;
}
//// v3
int find_lhs(const int *nums, int n) {
    HashMap count = {0};
    for (int i = 0; i < n; i++) ++*map_at(&count, nums[i]);
    long long best = 0;
    for (MapEntry *e = map_next(&count, NULL); e; e = map_next(&count, e)) {
        long long *up = map_find(&count, e->key + 1);
        if (up) best = lmax(best, e->value + *up);
    }
    map_free(&count);
    return (int)best;
}
//// test
TEST(examples) {
    CHECK_INT(5, find_lhs(INTS(1, 3, 2, 2, 5, 2, 3, 7)));
    CHECK_INT(2, find_lhs(INTS(1, 2, 3, 4)));
    CHECK_INT(0, find_lhs(INTS(1, 1, 1, 1)));
}
