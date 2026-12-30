//// h
/* Returns the smallest area of a rectangle with sides parallel to the axes whose corners are 4 of the n points, or 0. */
int min_area_rect(int (*points)[2], int n);
//// v1
static int by_x_and_y(const void *a, const void *b) {
    const int *p = a, *q = b;
    return p[0] != q[0] ? cmp_int(p, q) : cmp_int(p + 1, q + 1);
}

int min_area_rect(int (*points)[2], int n) {
    int (*p)[2] = xmalloc((size_t)n * sizeof *p), best = INT_MAX;
    memcpy(p, points, (size_t)n * sizeof *p);
    qsort(p, (size_t)n, sizeof *p, by_x_and_y);
    HashMap last = {0}; /* pair of y values -> last x with points at both */
    for (int j = 0; j < n; j++) {
        for (int i = j - 1; i >= 0 && p[i][0] == p[j][0]; i--) {
            long long pair = p[i][1] * 100000LL + p[j][1], *before = map_find(&last, pair);
            if (before) best = imin(best, (p[j][0] - (int)*before) * (p[j][1] - p[i][1]));
            map_put(&last, pair, p[j][0]);
        }
    }
    map_free(&last);
    free(p);
    return best == INT_MAX ? 0 : best;
}
//// v2
static long long key(int x, int y) { return x * 100000LL + y; }

int min_area_rect(int (*points)[2], int n) {
    HashMap set = {0};
    int best = INT_MAX;
    for (int i = 0; i < n; i++) map_add(&set, key(points[i][0], points[i][1]));
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            const int *a = points[i], *b = points[j];
            int area = abs(a[0] - b[0]) * abs(a[1] - b[1]);
            if (area == 0 || area >= best) continue;
            if (map_has(&set, key(a[0], b[1])) && map_has(&set, key(b[0], a[1]))) best = area;
        }
    }
    map_free(&set);
    return best == INT_MAX ? 0 : best;
}
//// test
TEST(examples) {
    CHECK_INT(4, min_area_rect(ROWS(2, {1, 1}, {1, 3}, {3, 1}, {3, 3}, {2, 2})));
    CHECK_INT(2, min_area_rect(ROWS(2, {1, 1}, {1, 3}, {3, 1}, {3, 3}, {4, 1}, {4, 3})));
    CHECK_INT(0, min_area_rect(ROWS(2, {0, 0}, {1, 1}, {2, 2})));
    CHECK_INT(1600000000, min_area_rect(ROWS(2, {0, 0}, {0, 40000}, {40000, 0}, {40000, 40000})));
}
