//// h
/* Merges the intervals that overlap or touch; the result is sorted. The caller frees it. */
Vec2 merge(int (*intervals)[2], int n);
//// v1
/* Adds [start, end] to the sorted, disjoint list. */
static Vec2 insert(Vec2 *list, int start, int end) {
    Vec2 out = {0};
    int i = 0;
    while (i < list->len && list->data[i].data[1] < start) vec2_push(&out, list->data[i++]);
    for (; i < list->len && list->data[i].data[0] <= end; i++) {
        start = imin(start, list->data[i].data[0]);
        end = imax(end, list->data[i].data[1]);
        vec_free(&list->data[i]);
    }
    vec2_push(&out, vec_copy((int[]){start, end}, 2));
    while (i < list->len) vec2_push(&out, list->data[i++]);
    free(list->data); /* its rows have moved to out */
    return out;
}

Vec2 merge(int (*intervals)[2], int n) {
    Vec2 merged = {0};
    for (int i = 0; i < n; i++) merged = insert(&merged, intervals[i][0], intervals[i][1]);
    return merged;
}
//// v2
Vec2 merge(int (*intervals)[2], int n) {
    int (*sorted)[2] = xmalloc((size_t)n * sizeof *sorted);
    memcpy(sorted, intervals, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, cmp_first);
    Vec2 out = {0};
    for (int i = 0; i < n; i++) {
        int *last_end = out.len > 0 ? &out.data[out.len - 1].data[1] : NULL;
        if (last_end && sorted[i][0] <= *last_end) {
            *last_end = imax(*last_end, sorted[i][1]);
        } else {
            vec2_push(&out, vec_copy(sorted[i], 2));
        }
    }
    free(sorted);
    return out;
}
//// test
TEST(example1) {
    CHECK_VEC2("[[1,6],[8,10],[15,18]]", merge(ROWS(2, {1, 3}, {2, 6}, {8, 10}, {15, 18})));
}

TEST(touching) {
    CHECK_VEC2("[[1,5]]", merge(ROWS(2, {1, 4}, {4, 5})));
}

TEST(unsorted_and_nested) {
    CHECK_VEC2("[[0,5]]", merge(ROWS(2, {2, 3}, {0, 5}, {1, 4})));
}
