//// h
/*
 * One person learns a secret on day 1. Everybody tells one new person per day from delay days after learning it on, and
 * forgets it after forget days. Returns how many know it at the end of day n, modulo 1,000,000,007.
 */
int people_aware_of_secret(int n, int delay, int forget);
//// v1
int people_aware_of_secret(int n, int delay, int forget) {
    const int mod = 1000000007;
    int *fresh = xcalloc((size_t)n + 1, sizeof *fresh); /* people who learn it on each day */
    long long know = 0;
    fresh[1] = 1;
    for (int day = 1; day <= n; day++) {
        for (int later = day + delay; later < day + forget && later <= n; later++) {
            fresh[later] = (fresh[later] + fresh[day]) % mod;
        }
        if (day + forget > n) know += fresh[day];
    }
    free(fresh);
    return (int)(know % mod);
}
//// v2
int people_aware_of_secret(int n, int delay, int forget) {
    const int mod = 1000000007;
    int *fresh = xcalloc((size_t)n + 1, sizeof *fresh); /* people who learn it on each day */
    long long sharing = 0, know = 0;
    fresh[1] = 1;
    for (int day = 2; day <= n; day++) {
        if (day > delay) sharing += fresh[day - delay];
        if (day > forget) sharing += mod - fresh[day - forget];
        sharing %= mod;
        fresh[day] = (int)sharing;
    }
    for (int day = n - forget + 1; day <= n; day++) know += fresh[day];
    free(fresh);
    return (int)(know % mod);
}
//// test
TEST(examples) {
    CHECK_INT(5, people_aware_of_secret(6, 2, 4));
    CHECK_INT(6, people_aware_of_secret(4, 1, 3));
    CHECK_INT(653668527, people_aware_of_secret(684, 18, 496));
}
