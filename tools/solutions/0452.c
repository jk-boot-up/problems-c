//// h
/* points[i] is the first and last x of a balloon. Returns the fewest vertical arrows that burst them all. */
int find_min_arrow_shots(int (*points)[2], int n);
//// v1
int find_min_arrow_shots(int (*points)[2], int n) {
    int (*p)[2] = xmalloc((size_t)n * sizeof *p);
    memcpy(p, points, (size_t)n * sizeof *p);
    qsort(p, (size_t)n, sizeof *p, cmp_first);
    int arrows = 1, end = p[0][1]; /* end of the part shared by the current group */
    for (int i = 1; i < n; i++) {
        if (p[i][0] > end) {
            arrows++;
            end = p[i][1];
        } else {
            end = imin(end, p[i][1]);
        }
    }
    free(p);
    return arrows;
}
//// v2
static int by_end(const void *a, const void *b) {
    return cmp_int((const int *)a + 1, (const int *)b + 1);
}

int find_min_arrow_shots(int (*points)[2], int n) {
    int (*p)[2] = xmalloc((size_t)n * sizeof *p);
    memcpy(p, points, (size_t)n * sizeof *p);
    qsort(p, (size_t)n, sizeof *p, by_end);
    int arrows = 1, x = p[0][1];
    for (int i = 1; i < n; i++) {
        if (p[i][0] > x) {
            arrows++;
            x = p[i][1];
        }
    }
    free(p);
    return arrows;
}
//// sub
Compare with `Integer.compare` to avoid overflow. => Compare with `<` and `>` rather than subtracting, to avoid overflow.
//// test
TEST(overlapping) {
    CHECK_INT(2, find_min_arrow_shots(ROWS(2, {10, 16}, {2, 8}, {1, 6}, {7, 12})));
}

TEST(disjoint) {
    CHECK_INT(4, find_min_arrow_shots(ROWS(2, {1, 2}, {3, 4}, {5, 6}, {7, 8})));
}

TEST(touching) {
    CHECK_INT(2, find_min_arrow_shots(ROWS(2, {1, 2}, {2, 3}, {3, 4}, {4, 5})));
}

TEST(extreme_values) {
    CHECK_INT(2, find_min_arrow_shots(ROWS(2, {-2147483646, -2147483645}, {2147483646, 2147483647})));
}
