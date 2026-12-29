//// h
/* Returns the smallest 32-bit number above n with the same digits, or -1 if there is none. */
int next_greater_element(int n);
//// v1
/* Puts the digits of rest behind number in all orders and keeps the smallest result above n in best. */
static void build(const char *rest, long long number, int n, long long *best) {
    if (!*rest) {
        if (number > n) *best = lmin(*best, number);
        return;
    }
    for (int i = 0; rest[i]; i++) {
        if (strchr(rest, rest[i]) != rest + i) continue; /* the same digit was tried here already */
        char others[12];
        memcpy(others, rest, (size_t)i);
        strcpy(others + i, rest + i + 1);
        build(others, 10 * number + rest[i] - '0', n, best);
    }
}

int next_greater_element(int n) {
    char digits[12];
    snprintf(digits, sizeof digits, "%d", n);
    long long best = LLONG_MAX;
    build(digits, 0, n, &best);
    return best > INT_MAX ? -1 : (int)best;
}
//// v2
static void swap_char(char *a, char *b) {
    char t = *a;
    *a = *b;
    *b = t;
}

int next_greater_element(int n) {
    char d[12];
    int length = snprintf(d, sizeof d, "%d", n), i = length - 2, j = length - 1;
    while (i >= 0 && d[i] >= d[i + 1]) i--;
    if (i < 0) return -1;
    while (d[j] <= d[i]) j--;
    swap_char(&d[i], &d[j]);
    for (int l = i + 1, r = length - 1; l < r; l++, r--) swap_char(&d[l], &d[r]);
    long long value = strtoll(d, NULL, 10);
    return value > INT_MAX ? -1 : (int)value;
}
//// test
TEST(next) {
    CHECK_INT(21, next_greater_element(12));
    CHECK_INT(-1, next_greater_element(21));
    CHECK_INT(-1, next_greater_element(2147483486));
    CHECK_INT(230412, next_greater_element(230241));
    CHECK_INT(-1, next_greater_element(1999999999));
}
