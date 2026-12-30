//// h
/* Adds [start, end] to the sorted, disjoint intervals and merges where needed. The caller frees the result. */
Vec2 insert(int (*intervals)[2], int n, int start, int end);
//// v1
Vec2 insert(int (*intervals)[2], int n, int start, int end) {
    int (*all)[2] = xmalloc((size_t)(n + 1) * sizeof *all);
    if (n > 0) memcpy(all, intervals, (size_t)n * sizeof *all);
    all[n][0] = start;
    all[n][1] = end;
    qsort(all, (size_t)n + 1, sizeof *all, cmp_first);
    Vec2 out = {0};
    for (int i = 0; i <= n; i++) {
        int *last_end = out.len > 0 ? &out.data[out.len - 1].data[1] : NULL;
        if (last_end && *last_end >= all[i][0]) *last_end = imax(*last_end, all[i][1]);
        else vec2_push(&out, vec_copy(all[i], 2));
    }
    free(all);
    return out;
}
//// v2
Vec2 insert(int (*intervals)[2], int n, int start, int end) {
    Vec2 out = {0};
    int i = 0;
    while (i < n && intervals[i][1] < start) vec2_push(&out, vec_copy(intervals[i++], 2));
    while (i < n && intervals[i][0] <= end) {
        start = imin(start, intervals[i][0]);
        end = imax(end, intervals[i][1]);
        i++;
    }
    vec2_push(&out, vec_copy((int[]){start, end}, 2));
    while (i < n) vec2_push(&out, vec_copy(intervals[i++], 2));
    return out;
}
//// test
TEST(example1) {
    CHECK_VEC2("[[1,5],[6,9]]", insert(ROWS(2, {1, 3}, {6, 9}), 2, 5));
}

TEST(merges_several) {
    CHECK_VEC2("[[1,2],[3,10],[12,16]]", insert(ROWS(2, {1, 2}, {3, 5}, {6, 7}, {8, 10}, {12, 16}), 4, 8));
}

TEST(into_empty) {
    CHECK_VEC2("[[5,7]]", insert(NULL, 0, 5, 7));
}
