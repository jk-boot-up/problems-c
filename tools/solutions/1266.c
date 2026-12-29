//// h
/* A step goes to any of the 8 neighbours of a point. Returns the fewest steps to visit the n points in the given order. */
int min_time_to_visit_all_points(int (*points)[2], int n);
//// v1
int min_time_to_visit_all_points(int (*points)[2], int n) {
    int x = points[0][0], y = points[0][1], time = 0;
    for (int i = 1; i < n; i++) {
        for (; x != points[i][0] || y != points[i][1]; time++) {
            x += cmp_int(&points[i][0], &x); /* 1, 0 or -1 */
            y += cmp_int(&points[i][1], &y);
        }
    }
    return time;
}
//// v2
int min_time_to_visit_all_points(int (*points)[2], int n) {
    int time = 0;
    for (int i = 1; i < n; i++) time += imax(abs(points[i][0] - points[i - 1][0]), abs(points[i][1] - points[i - 1][1]));
    return time;
}
//// test
TEST(examples) {
    CHECK_INT(7, min_time_to_visit_all_points(ROWS(2, {1, 1}, {3, 4}, {-1, 0})));
    CHECK_INT(5, min_time_to_visit_all_points(ROWS(2, {3, 2}, {-2, 2})));
    CHECK_INT(0, min_time_to_visit_all_points(ROWS(2, {4, 4})));
}
