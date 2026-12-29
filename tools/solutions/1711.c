//// h
/*
 * Returns the number of pairs of dishes whose sum is a power of two (1 counts too), modulo 1,000,000,007. The n numbers are
 * from 0 to 2^20.
 */
int count_pairs(const int *deliciousness, int n);
//// v1
int count_pairs(const int *deliciousness, int n) {
    long long meals = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            int sum = deliciousness[i] + deliciousness[j];
            meals += sum > 0 && (sum & (sum - 1)) == 0;
        }
    }
    return (int)(meals % 1000000007);
}
//// v2
int count_pairs(const int *deliciousness, int n) {
    HashMap seen = {0}; /* number -> how often */
    long long meals = 0;
    for (int i = 0; i < n; i++) {
        for (int power = 1; power <= 1 << 21; power *= 2) meals += map_get(&seen, power - deliciousness[i], 0);
        ++*map_at(&seen, deliciousness[i]);
    }
    map_free(&seen);
    return (int)(meals % 1000000007);
}
//// test
TEST(examples) {
    CHECK_INT(4, count_pairs(INTS(1, 3, 5, 7, 9)));
    CHECK_INT(15, count_pairs(INTS(1, 1, 1, 3, 3, 3, 7)));
    CHECK_INT(1, count_pairs(INTS(0, 1)));
    CHECK_INT(1, count_pairs(INTS(1048576, 1048576)));
}
