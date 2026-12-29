//// h
/*
 * Each of the n brackets {upper, percent} taxes the part of the income between the upper limit before it and its own one.
 * Returns the total tax. The last upper limit is not below the income.
 */
double calculate_tax(int (*brackets)[2], int n, int income);
//// v1
double calculate_tax(int (*brackets)[2], int n, int income) {
    int tax = 0, limit = 0, rate = 0;
    for (int i = 0; i < n; i++) {
        tax += imax(0, income - limit) * (brackets[i][1] - rate);
        limit = brackets[i][0];
        rate = brackets[i][1];
    }
    return tax / 100.0;
}
//// v2
double calculate_tax(int (*brackets)[2], int n, int income) {
    int tax = 0, lower = 0;
    for (int i = 0; i < n && income > lower; i++) {
        tax += (imin(brackets[i][0], income) - lower) * brackets[i][1];
        lower = brackets[i][0];
    }
    return tax / 100.0;
}
//// test
TEST(examples) {
    CHECK_NEAR(2.65, calculate_tax(ROWS(2, {3, 50}, {7, 10}, {12, 25}), 10));
    CHECK_NEAR(0.25, calculate_tax(ROWS(2, {1, 0}, {4, 25}, {5, 50}), 2));
    CHECK_NEAR(0.0, calculate_tax(ROWS(2, {2, 50}), 0));
}
