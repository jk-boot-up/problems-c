//// h
/*
 * Each attack, at the ascending times in time_series, poisons for duration seconds from then on. Returns the number of
 * poisoned seconds.
 */
int find_poisoned_duration(const int *time_series, int n, int duration);
//// v1
int find_poisoned_duration(const int *time_series, int n, int duration) {
    int total = 0, end = 0;
    for (int i = 0; i < n; i++) {
        int t = time_series[i];
        total += t + duration - imax(end, t);
        end = t + duration;
    }
    return total;
}
//// v2
int find_poisoned_duration(const int *time_series, int n, int duration) {
    int total = duration;
    for (int i = 1; i < n; i++) total += imin(duration, time_series[i] - time_series[i - 1]);
    return total;
}
//// test
TEST(examples) {
    CHECK_INT(4, find_poisoned_duration(INTS(1, 4), 2));
    CHECK_INT(3, find_poisoned_duration(INTS(1, 2), 2));
    CHECK_INT(0, find_poisoned_duration(INTS(1, 2), 0));
    CHECK_INT(5, find_poisoned_duration(INTS(3), 5));
}
