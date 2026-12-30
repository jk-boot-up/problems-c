//// h
/*
 * n buildings stand in a row; the first has height 0, and neighbours differ by at most 1. Each of the count restrictions
 * {building, height} limits one building. Returns the largest possible height.
 */
int max_building(int n, int (*restrictions)[2], int count);
//// v1
int max_building(int n, int (*restrictions)[2], int count) {
    int r = count + 1, (*limits)[2] = xmalloc((size_t)r * sizeof *limits);
    limits[0][0] = 1;
    limits[0][1] = 0;
    if (count > 0) memcpy(limits + 1, restrictions, (size_t)count * sizeof *limits);
    qsort(limits, (size_t)r, sizeof *limits, cmp_first);
    int best = 0, last = 1, last_height = 0;
    for (int i = 0; i < r; i++) {
        int id = limits[i][0], height = limits[i][1];
        for (int j = 0; j < r; j++) height = imin(height, limits[j][1] + abs(id - limits[j][0]));
        best = imax(best, (height + last_height + id - last) / 2);
        last = id;
        last_height = height;
    }
    free(limits);
    return imax(best, last_height + n - last);
}
//// v2
int max_building(int n, int (*restrictions)[2], int count) {
    int r = count + 1, (*limit)[2] = xmalloc((size_t)r * sizeof *limit);
    limit[0][0] = 1;
    limit[0][1] = 0;
    if (count > 0) memcpy(limit + 1, restrictions, (size_t)count * sizeof *limit);
    qsort(limit, (size_t)r, sizeof *limit, cmp_first);
    for (int i = 1; i < r; i++) limit[i][1] = imin(limit[i][1], limit[i - 1][1] + limit[i][0] - limit[i - 1][0]);
    int best = limit[r - 1][1] + n - limit[r - 1][0];
    for (int i = r - 2; i >= 0; i--) {
        int distance = limit[i + 1][0] - limit[i][0];
        limit[i][1] = imin(limit[i][1], limit[i + 1][1] + distance);
        best = imax(best, (limit[i][1] + limit[i + 1][1] + distance) / 2);
    }
    free(limit);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(2, max_building(5, ROWS(2, {2, 1}, {4, 1})));
    CHECK_INT(5, max_building(6, NULL, 0));
    CHECK_INT(5, max_building(10, ROWS(2, {5, 3}, {2, 5}, {7, 4}, {10, 3})));
    CHECK_INT(999999999, max_building(1000000000, NULL, 0));
}
