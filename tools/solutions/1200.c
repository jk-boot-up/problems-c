//// h
/* The numbers are different. Returns all pairs {a, b}, a < b, with the smallest difference, in ascending order. */
Vec2 minimum_abs_difference(const int *arr, int n);
//// v1
static int by_first(const void *a, const void *b) {
    return cmp_int(((const Vec *)a)->data, ((const Vec *)b)->data);
}

Vec2 minimum_abs_difference(const int *arr, int n) {
    Vec2 pairs = {0};
    int best = INT_MAX;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int pair[] = {imin(arr[i], arr[j]), imax(arr[i], arr[j])}, gap = pair[1] - pair[0];
            if (gap < best) {
                best = gap;
                vec2_free(&pairs);
                pairs = (Vec2){0};
            }
            if (gap == best) vec2_push(&pairs, vec_copy(pair, 2));
        }
    }
    if (pairs.len > 0) qsort(pairs.data, (size_t)pairs.len, sizeof *pairs.data, by_first);
    return pairs;
}
//// v2
Vec2 minimum_abs_difference(const int *arr, int n) {
    int *a = copy_ints(arr, n), best = INT_MAX;
    Vec2 pairs = {0};
    sort_ints(a, n);
    for (int i = 1; i < n; i++) best = imin(best, a[i] - a[i - 1]);
    for (int i = 1; i < n; i++) {
        if (a[i] - a[i - 1] == best) vec2_push(&pairs, vec_copy(a + i - 1, 2));
    }
    free(a);
    return pairs;
}
//// test
TEST(examples) {
    CHECK_VEC2("[[1,2],[2,3],[3,4]]", minimum_abs_difference(INTS(4, 2, 1, 3)));
    CHECK_VEC2("[[1,3]]", minimum_abs_difference(INTS(1, 3, 6, 10, 15)));
    CHECK_VEC2("[[-14,-10],[19,23],[23,27]]", minimum_abs_difference(INTS(3, 8, -10, 23, 19, -4, -14, 27)));
}
