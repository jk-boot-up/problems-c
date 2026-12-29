//// h
/*
 * Divides piles of candies; each of the k children gets one part of a single pile, and all parts are equally large. Returns
 * the largest possible size of a part.
 */
int maximum_candies(const int *candies, int n, long long k);
//// v1
int maximum_candies(const int *candies, int n, long long k) {
    int share = 0;
    for (int i = 0; i < n; i++) share = imax(share, candies[i]);
    for (; share > 0; share--) {
        long long children = 0;
        for (int i = 0; i < n; i++) children += candies[i] / share;
        if (children >= k) break;
    }
    return share;
}
//// v2
int maximum_candies(const int *candies, int n, long long k) {
    int lo = 0, hi = 0;
    for (int i = 0; i < n; i++) hi = imax(hi, candies[i]);
    while (lo < hi) {
        int share = lo + (hi - lo + 1) / 2;
        long long children = 0;
        for (int i = 0; i < n; i++) children += candies[i] / share;
        if (children >= k) lo = share; else hi = share - 1;
    }
    return lo;
}
//// test
TEST(examples) {
    CHECK_INT(5, maximum_candies(INTS(5, 8, 6), 3));
    CHECK_INT(0, maximum_candies(INTS(2, 5), 11));
    CHECK_INT(4, maximum_candies(INTS(9, 9), 4));
    CHECK_INT(1, maximum_candies(INTS(3, 4), 7));
}
