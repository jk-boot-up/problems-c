//// h
/* Returns the number of pairs of songs whose times together are a multiple of 60. */
int num_pairs_divisible_by60(const int *time, int n);
//// v1
int num_pairs_divisible_by60(const int *time, int n) {
    int pairs = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) pairs += (time[i] + time[j]) % 60 == 0;
    }
    return pairs;
}
//// v2
int num_pairs_divisible_by60(const int *time, int n) {
    int count[60] = {0}, pairs = 0; /* earlier songs per remainder */
    for (int i = 0; i < n; i++) {
        int rest = time[i] % 60;
        pairs += count[(60 - rest) % 60];
        count[rest]++;
    }
    return pairs;
}
//// test
TEST(examples) {
    CHECK_INT(3, num_pairs_divisible_by60(INTS(30, 20, 150, 100, 40)));
    CHECK_INT(3, num_pairs_divisible_by60(INTS(60, 60, 60)));
    CHECK_INT(0, num_pairs_divisible_by60(INTS(1)));
    CHECK_INT(1, num_pairs_divisible_by60(INTS(418, 204, 77, 278, 239, 457, 284, 263, 372, 279, 476, 416, 360, 18)));
}
