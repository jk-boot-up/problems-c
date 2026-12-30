//// h
/*
 * Returns the palindrome closest to the number n (up to 18 digits) that is not n itself; of two equally close ones the
 * smaller one. The caller frees the result.
 */
char *nearest_palindromic(const char *n);
//// v1
static bool is_palindrome(long long x) {
    long long reversed = 0;
    for (long long rest = x; rest > 0; rest /= 10) reversed = 10 * reversed + rest % 10;
    return reversed == x;
}

char *nearest_palindromic(const char *n) {
    long long number = strtoll(n, NULL, 10), result = -1;
    for (long long distance = 1; result < 0; distance++) {
        if (number >= distance && is_palindrome(number - distance)) result = number - distance;
        else if (is_palindrome(number + distance)) result = number + distance;
    }
    StrBuf out = {0};
    sb_int(&out, result);
    return sb_take(&out);
}
//// v2
typedef unsigned long long Number; /* one candidate for 18 digits has 20 digits */

/* Returns the palindrome with so many digits that begins with the prefix. */
static Number mirror(Number prefix, int digits) {
    Number result = prefix;
    for (Number rest = digits % 2 == 0 ? prefix : prefix / 10; rest > 0; rest /= 10) result = 10 * result + rest % 10;
    return result;
}

static Number power_of_ten(int exponent) {
    Number p = 1;
    while (exponent-- > 0) p *= 10;
    return p;
}

char *nearest_palindromic(const char *n) {
    int d = (int)strlen(n);
    Number number = strtoull(n, NULL, 10), prefix = number / power_of_ten(d / 2), best = 0, distance = ULLONG_MAX;
    Number candidates[] = {power_of_ten(d - 1) - 1, power_of_ten(d) + 1, mirror(prefix - 1, d), mirror(prefix, d),
                           mirror(prefix + 1, d)};
    for (int i = 0; i < 5; i++) {
        Number c = candidates[i], now = c > number ? c - number : number - c;
        if (c == number || now > distance || (now == distance && c > best)) continue;
        best = c;
        distance = now;
    }
    char *out = xmalloc(24);
    snprintf(out, 24, "%llu", best);
    return out;
}
//// test
TEST(examples) {
    CHECK_STR_FREE("121", nearest_palindromic("123"));
    CHECK_STR_FREE("0", nearest_palindromic("1"));
    CHECK_STR_FREE("9", nearest_palindromic("10"));
    CHECK_STR_FREE("9", nearest_palindromic("11"));
    CHECK_STR_FREE("101", nearest_palindromic("99"));
    CHECK_STR_FREE("999", nearest_palindromic("1000"));
    CHECK_STR_FREE("1001", nearest_palindromic("999"));
    CHECK_STR_FREE("88", nearest_palindromic("89"));
    CHECK_STR_FREE("12344321", nearest_palindromic("12345678"));
}

TEST(largest_number) {
    CHECK_STR_FREE("1000000000000000001", nearest_palindromic("999999999999999999"));
}
