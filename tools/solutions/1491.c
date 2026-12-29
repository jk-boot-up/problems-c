//// h
/* All salaries are different, and there are at least three. Returns the average without the lowest and the highest one. */
double average(const int *salary, int n);
//// v1
double average(const int *salary, int n) {
    int *sorted = copy_ints(salary, n);
    sort_ints(sorted, n);
    double sum = 0;
    for (int i = 1; i < n - 1; i++) sum += sorted[i];
    free(sorted);
    return sum / (n - 2);
}
//// v2
double average(const int *salary, int n) {
    long long sum = 0;
    int min = INT_MAX, max = INT_MIN;
    for (int i = 0; i < n; i++) {
        sum += salary[i];
        min = imin(min, salary[i]);
        max = imax(max, salary[i]);
    }
    return (double)(sum - min - max) / (n - 2);
}
//// test
TEST(examples) {
    CHECK_NEAR(2500.0, average(INTS(4000, 3000, 1000, 2000)));
    CHECK_NEAR(2000.0, average(INTS(1000, 2000, 3000)));
    CHECK_NEAR(3500.0, average(INTS(6000, 5000, 4000, 3000, 2000, 1000)));
}
