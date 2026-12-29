//// h
/* n bulbs are off. In round i = 1 to n, every i-th bulb is switched. Returns how many are on at the end. */
int bulb_switch(int n);
//// v1
int bulb_switch(int n) {
    int count = 0;
    for (long long square = 1; square <= n; square += 2LL * count + 1) count++;
    return count;
}
//// v2
int bulb_switch(int n) {
    int r = (int)sqrt(n);
    while ((long long)r * r > n) r--; /* correct a possible rounding error */
    while ((r + 1LL) * (r + 1) <= n) r++;
    return r;
}
//// test
TEST(bulbs) {
    int cases[][2] = {{0, 0}, {1, 1}, {3, 1}, {4, 2}, {10, 3}, {99, 9}, {100, 10}, {1000000000, 31622}};
    for (int i = 0; i < 8; i++) CHECK_INT(cases[i][1], bulb_switch(cases[i][0]));
}

TEST(matches_simulation) {
    for (int n = 0; n <= 60; n++) {
        bool on[61] = {0};
        int count = 0;
        for (int i = 1; i <= n; i++) {
            for (int k = i; k <= n; k += i) on[k] = !on[k];
        }
        for (int k = 1; k <= n; k++) count += on[k];
        CHECK_INT(count, bulb_switch(n));
    }
}
