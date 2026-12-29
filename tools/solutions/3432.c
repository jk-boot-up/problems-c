//// h
/*
 * Returns the number of places to cut the array into two parts, both not empty, so that the difference of their sums is even.
 */
int count_partitions(const int *nums, int n);
//// v1
int count_partitions(const int *nums, int n) {
    int count = 0;
    for (int i = 0; i < n - 1; i++) {
        int difference = 0;
        for (int j = 0; j < n; j++) difference += j <= i ? nums[j] : -nums[j];
        count += difference % 2 == 0;
    }
    return count;
}
//// v2
int count_partitions(const int *nums, int n) {
    int total = 0;
    for (int i = 0; i < n; i++) total += nums[i];
    return total % 2 == 0 ? n - 1 : 0;
}
//// test
TEST(examples) {
    CHECK_INT(4, count_partitions(INTS(10, 10, 3, 7, 6)));
    CHECK_INT(0, count_partitions(INTS(1, 2, 2)));
    CHECK_INT(3, count_partitions(INTS(2, 4, 6, 8)));
}
