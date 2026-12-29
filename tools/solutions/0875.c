//// h
/* Each hour, up to k bananas of one pile are eaten. Returns the smallest k that empties n piles in h hours (h >= n). */
int min_eating_speed(const int *piles, int n, int h);
//// v1
static long long hours(const int *piles, int n, int speed) {
    long long hours = 0;
    for (int i = 0; i < n; i++) hours += (piles[i] - 1) / speed + 1;
    return hours;
}

int min_eating_speed(const int *piles, int n, int h) {
    int speed = 1;
    while (hours(piles, n, speed) > h) speed++;
    return speed;
}
//// v2
int min_eating_speed(const int *piles, int n, int h) {
    int lo = 1, hi = 1;
    for (int i = 0; i < n; i++) hi = imax(hi, piles[i]);
    while (lo < hi) {
        int k = lo + (hi - lo) / 2;
        long long hours = 0;
        for (int i = 0; i < n; i++) hours += (piles[i] - 1) / k + 1; /* piles[i] / k, rounded up */
        if (hours <= h) hi = k; else lo = k + 1;
    }
    return lo;
}
//// test
TEST(examples) {
    CHECK_INT(4, min_eating_speed(INTS(3, 6, 7, 11), 8));
    CHECK_INT(30, min_eating_speed(INTS(30, 11, 23, 4, 20), 5));
    CHECK_INT(23, min_eating_speed(INTS(30, 11, 23, 4, 20), 6));
}

TEST(huge) {
    CHECK_INT(2, min_eating_speed(INTS(1000000000, 1000000000), 1000000000));
}
