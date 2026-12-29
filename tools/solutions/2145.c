//// h
/*
 * differences holds the n differences between neighbours of a hidden sequence. Returns how many such sequences have only
 * numbers from lower to upper.
 */
int number_of_arrays(const int *differences, int n, int lower, int upper);
//// v1
int number_of_arrays(const int *differences, int n, int lower, int upper) {
    int count = 0;
    for (int start = lower; start <= upper; start++) {
        long long value = start;
        int i = 0;
        while (i < n && lower <= value + differences[i] && value + differences[i] <= upper) value += differences[i++];
        count += i == n;
    }
    return count;
}
//// v2
int number_of_arrays(const int *differences, int n, int lower, int upper) {
    long long value = 0, min = 0, max = 0; /* of the sequence that starts with 0 */
    for (int i = 0; i < n; i++) {
        value += differences[i];
        min = lmin(min, value);
        max = lmax(max, value);
    }
    return (int)lmax(0, (upper - lower) - (max - min) + 1);
}
//// test
TEST(examples) {
    CHECK_INT(2, number_of_arrays(INTS(1, -3, 4), 1, 6));
    CHECK_INT(4, number_of_arrays(INTS(3, -4, 5, 1, -2), -4, 5));
    CHECK_INT(0, number_of_arrays(INTS(4, -7, 2), 3, 6));
}
