//// h
/* Returns whether n is positive and has no prime factors except 2, 3 and 5. */
bool is_ugly(int n);
//// v1
bool is_ugly(int n) {
    if (n <= 0) return false;
    for (int p = 2; (long long)p * p <= n; p++) {
        while (n % p == 0) {
            if (p > 5) return false;
            n /= p;
        }
    }
    return n <= 5;
}
//// v2
bool is_ugly(int n) {
    if (n <= 0) return false;
    while (n % 2 == 0) n /= 2;
    while (n % 3 == 0) n /= 3;
    while (n % 5 == 0) n /= 5;
    return n == 1;
}
//// test
TEST(check) {
    int ugly[] = {6, 1, 8, 30}, others[] = {14, 0, -6, 7, INT_MAX};
    for (int i = 0; i < 4; i++) CHECK(is_ugly(ugly[i]));
    for (int i = 0; i < 5; i++) CHECK(!is_ugly(others[i]));
}
