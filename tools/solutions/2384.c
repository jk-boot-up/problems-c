//// h
/*
 * Returns the largest palindrome without leading zeros that can be formed from some of the digits of num, in any order. The
 * caller frees it.
 */
char *largest_palindromic(const char *num);
//// v1
char *largest_palindromic(const char *num) {
    int n = (int)strlen(num);
    char *digits = copy_str(num), middle = '\0';
    qsort(digits, (size_t)n, 1, cmp_char);
    StrBuf out = {0}; /* the left half first */
    for (int i = n - 1; i >= 0; i--) {
        if (i > 0 && digits[i] == digits[i - 1]) {
            if (digits[i] != '0' || out.len > 0) sb_char(&out, digits[i]);
            i--;
        } else if (!middle) {
            middle = digits[i];
        }
    }
    int half = (int)out.len;
    if (middle) sb_char(&out, middle);
    while (half > 0) sb_char(&out, out.data[--half]);
    if (out.len == 0) sb_char(&out, '0');
    free(digits);
    return sb_take(&out);
}
//// v2
char *largest_palindromic(const char *num) {
    int count[10] = {0}, middle = -1;
    for (; *num; num++) count[*num - '0']++;
    StrBuf out = {0}; /* the left half first */
    for (int d = 9; d >= 0; d--) {
        if (middle < 0 && count[d] % 2 == 1) middle = d;
        if (d == 0 && out.len == 0) break;
        for (int i = 0; i < count[d] / 2; i++) sb_char(&out, (char)('0' + d));
    }
    int half = (int)out.len;
    if (middle >= 0) sb_char(&out, (char)('0' + middle));
    while (half > 0) sb_char(&out, out.data[--half]);
    if (out.len == 0) sb_char(&out, '0');
    return sb_take(&out);
}
//// test
TEST(examples) {
    CHECK_STR_FREE("7449447", largest_palindromic("444947137"));
    CHECK_STR_FREE("9", largest_palindromic("00009"));
    CHECK_STR_FREE("0", largest_palindromic("0000"));
    CHECK_STR_FREE("1001", largest_palindromic("0011"));
    CHECK_STR_FREE("0", largest_palindromic("0"));
}
