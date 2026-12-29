//// h
/*
 * Returns the number of triples i < j < k whose numbers (0 to 100) have the sum target, modulo 1,000,000,007.
 */
int three_sum_multi(const int *arr, int n, int target);
//// v1
int three_sum_multi(const int *arr, int n, int target) {
    long long pairs[201] = {0}, total = 0; /* earlier pairs by their sum */
    for (int k = 0; k < n; k++) {
        int missing = target - arr[k];
        if (0 <= missing && missing <= 200) total += pairs[missing];
        for (int i = 0; i < k; i++) pairs[arr[i] + arr[k]]++;
    }
    return (int)(total % 1000000007);
}
//// v2
int three_sum_multi(const int *arr, int n, int target) {
    long long count[101] = {0}, total = 0;
    for (int i = 0; i < n; i++) count[arr[i]]++;
    for (int x = 0; x <= 100; x++) {
        for (int y = x; y <= 100; y++) {
            int z = target - x - y;
            if (z < y || z > 100) continue;
            if (x == z) total += count[x] * (count[x] - 1) * (count[x] - 2) / 6;
            else if (x == y) total += count[x] * (count[x] - 1) / 2 * count[z];
            else if (y == z) total += count[x] * (count[y] * (count[y] - 1) / 2);
            else total += count[x] * count[y] * count[z];
        }
    }
    return (int)(total % 1000000007);
}
//// test
TEST(examples) {
    CHECK_INT(20, three_sum_multi(INTS(1, 1, 2, 2, 3, 3, 4, 4, 5, 5), 8));
    CHECK_INT(12, three_sum_multi(INTS(1, 1, 2, 2, 2, 2), 5));
    CHECK_INT(1, three_sum_multi(INTS(2, 1, 3), 6));
    CHECK_INT(4, three_sum_multi(INTS(0, 0, 0, 0), 0));
}
