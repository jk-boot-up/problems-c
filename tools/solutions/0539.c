//// h
/* Returns the smallest difference in minutes between two of the n >= 2 times "HH:MM"; the clock starts again at 24:00. */
int find_min_difference(char *const *time_points, int n);
//// v1
int find_min_difference(char *const *time_points, int n) {
    int *minutes = xmalloc((size_t)n * sizeof *minutes);
    for (int i = 0; i < n; i++) minutes[i] = 60 * atoi(time_points[i]) + atoi(time_points[i] + 3);
    sort_ints(minutes, n);
    int best = minutes[0] + 1440 - minutes[n - 1];
    for (int i = 1; i < n; i++) best = imin(best, minutes[i] - minutes[i - 1]);
    free(minutes);
    return best;
}
//// v2
int find_min_difference(char *const *time_points, int n) {
    bool marked[1440] = {false};
    for (int i = 0; i < n; i++) {
        int minute = 60 * atoi(time_points[i]) + atoi(time_points[i] + 3);
        if (marked[minute]) return 0;
        marked[minute] = true;
    }
    int first = -1, last = -1, best = 1440;
    for (int minute = 0; minute < 1440; minute++) {
        if (!marked[minute]) continue;
        if (first < 0) first = minute;
        else best = imin(best, minute - last);
        last = minute;
    }
    return imin(best, first + 1440 - last);
}
//// test
TEST(examples) {
    CHECK_INT(1, find_min_difference(STRS("23:59", "00:00")));
    CHECK_INT(0, find_min_difference(STRS("00:00", "23:59", "00:00")));
    CHECK_INT(147, find_min_difference(STRS("05:31", "22:08", "00:35")));
    CHECK_INT(720, find_min_difference(STRS("12:00", "00:00")));
}
