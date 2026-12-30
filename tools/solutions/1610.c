//// h
/*
 * From (x, y), you see everything within the given angle (in degrees) and can turn around. Returns the largest number of
 * points visible at once; points at your own place are always visible.
 */
int visible_points(int (*points)[2], int n, int angle, int x, int y);
//// v1
int visible_points(int (*points)[2], int n, int angle, int x, int y) {
    const double pi = acos(-1);
    double *direction = xmalloc((size_t)n * sizeof *direction); /* in degrees */
    int size = 0, best = 0;
    for (int i = 0; i < n; i++) {
        int dx = points[i][0] - x, dy = points[i][1] - y;
        if (dx != 0 || dy != 0) direction[size++] = atan2(dy, dx) * 180 / pi;
    }
    for (int from = 0; from < size; from++) {
        int count = 0;
        for (int i = 0; i < size; i++) count += fmod(direction[i] - direction[from] + 360, 360) <= angle + 1e-9;
        best = imax(best, count);
    }
    free(direction);
    return best + n - size;
}
//// v2
static int cmp_double(const void *a, const void *b) {
    double x = *(const double *)a, y = *(const double *)b;
    return (x > y) - (x < y);
}

int visible_points(int (*points)[2], int n, int angle, int x, int y) {
    const double pi = acos(-1);
    double *direction = xmalloc(2 * (size_t)n * sizeof *direction); /* in degrees, each one also plus 360 */
    int size = 0, best = 0;
    for (int i = 0; i < n; i++) {
        int dx = points[i][0] - x, dy = points[i][1] - y;
        if (dx != 0 || dy != 0) direction[size++] = atan2(dy, dx) * 180 / pi;
    }
    qsort(direction, (size_t)size, sizeof *direction, cmp_double);
    for (int i = 0; i < size; i++) direction[size + i] = direction[i] + 360;
    for (int from = 0, to = 0; from < size; from++) {
        while (to < 2 * size && direction[to] - direction[from] <= angle + 1e-9) to++;
        best = imax(best, to - from);
    }
    free(direction);
    return best + n - size;
}
//// test
TEST(examples) {
    CHECK_INT(3, visible_points(ROWS(2, {2, 1}, {2, 2}, {3, 3}), 90, 1, 1));
    CHECK_INT(4, visible_points(ROWS(2, {2, 1}, {2, 2}, {3, 4}, {1, 1}), 90, 1, 1));
    CHECK_INT(1, visible_points(ROWS(2, {1, 0}, {2, 1}), 13, 1, 1));
    CHECK_INT(2, visible_points(ROWS(2, {0, 1}, {0, 0}), 60, 1, 1));
}
