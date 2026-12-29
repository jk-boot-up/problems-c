//// h
/* Returns whether the decimal digits of x read the same both ways; a minus sign counts as a character. */
bool is_palindrome(int x);
//// v1
bool is_palindrome(int x) {
    char s[12];
    int n = snprintf(s, sizeof s, "%d", x);
    for (int i = 0, j = n - 1; i < j; i++, j--) {
        if (s[i] != s[j]) return false;
    }
    return true;
}
//// v2
bool is_palindrome(int x) {
    if (x < 0 || (x % 10 == 0 && x != 0)) return false;
    int rev = 0;
    while (x > rev) {
        rev = rev * 10 + x % 10;
        x /= 10;
    }
    return x == rev || x == rev / 10;
}
//// sub
`String.valueOf(x)`, then compare => Write `x` into a string with `snprintf`, then compare
//// test
TEST(checks) {
    CHECK(is_palindrome(121));
    CHECK(!is_palindrome(-121));
    CHECK(!is_palindrome(10));
    CHECK(is_palindrome(0));
    CHECK(is_palindrome(1221));
    CHECK(is_palindrome(12321));
    CHECK(!is_palindrome(2147483647));
}
