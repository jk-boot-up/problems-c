//// h
/* Returns the sum of two numbers >= 0 that are given as texts; the caller frees it. */
char *add_strings(const char *num1, const char *num2);
//// v1
/* Returns num with zeros in front, so that it has n digits. */
static char *pad(const char *num, int n) {
    int zeros = n - (int)strlen(num);
    char *text = xmalloc((size_t)n + 1);
    memset(text, '0', (size_t)zeros);
    strcpy(text + zeros, num);
    return text;
}

char *add_strings(const char *num1, const char *num2) {
    int n = imax((int)strlen(num1), (int)strlen(num2)), carry = 0;
    char *a = pad(num1, n), *b = pad(num2, n), *sum = xmalloc((size_t)n + 1);
    for (int i = n - 1; i >= 0; i--) {
        carry += a[i] - '0' + b[i] - '0';
        sum[i + 1] = (char)('0' + carry % 10);
        carry /= 10;
    }
    sum[0] = '1';
    char *result = carry == 1 ? copy_mem(sum, n + 1) : copy_mem(sum + 1, n);
    free(a);
    free(b);
    free(sum);
    return result;
}
//// v2
char *add_strings(const char *num1, const char *num2) {
    StrBuf out = {0};
    int i = (int)strlen(num1) - 1, j = (int)strlen(num2) - 1, carry = 0;
    while (i >= 0 || j >= 0 || carry > 0) {
        if (i >= 0) carry += num1[i--] - '0';
        if (j >= 0) carry += num2[j--] - '0';
        sb_char(&out, (char)('0' + carry % 10));
        carry /= 10;
    }
    for (int l = 0, r = out.len - 1; l < r; l++, r--) { /* the last digit was written first */
        char t = out.data[l];
        out.data[l] = out.data[r];
        out.data[r] = t;
    }
    return sb_take(&out);
}
//// test
TEST(sums) {
    CHECK_STR_FREE("134", add_strings("11", "123"));
    CHECK_STR_FREE("533", add_strings("456", "77"));
    CHECK_STR_FREE("0", add_strings("0", "0"));
    CHECK_STR_FREE("1000", add_strings("999", "1"));
    CHECK_STR_FREE("10000", add_strings("1", "9999"));
    CHECK_STR_FREE("1111111111111111110", add_strings("123456789123456789", "987654321987654321"));
}
