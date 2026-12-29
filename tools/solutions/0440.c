//// h
/* Returns the k-th number if 1 to n are sorted as texts (1, 10, 11, ..., 2, 20, ...). */
int find_kth_number(int n, int k);
//// v1
int find_kth_number(int n, int k) {
    long long x = 1;
    for (int i = 1; i < k; i++) {
        if (10 * x <= n) {
            x *= 10;
        } else {
            while (x % 10 == 9 || x == n) x /= 10;
            x++;
        }
    }
    return (int)x;
}
//// v2
int find_kth_number(int n, int k) {
    long long x = 1;
    int steps = k - 1;
    while (steps > 0) {
        long long count = 0; /* numbers up to n that begin with x */
        for (long long from = x, to = x + 1; from <= n; from *= 10, to *= 10) count += lmin(n + 1LL, to) - from;
        if (count <= steps) {
            steps -= (int)count;
            x++;
        } else {
            steps--;
            x *= 10;
        }
    }
    return (int)x;
}
//// test
TEST(examples) {
    CHECK_INT(10, find_kth_number(13, 2));
    CHECK_INT(1, find_kth_number(1, 1));
    CHECK_INT(9, find_kth_number(13, 13));
    CHECK_INT(999999, find_kth_number(1000000, 1000000));
    CHECK_INT(17, find_kth_number(100, 10));
}
