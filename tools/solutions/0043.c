//// h
/* Returns the product of two decimal numbers as text. The caller frees it. */
char *multiply(const char *num1, const char *num2);
//// v1
/* Returns a + b and frees a. */
static char *add(char *a, const char *b) {
    int i = (int)strlen(a), j = (int)strlen(b), k = imax(i, j) + 1, carry = 0;
    char *sum = xmalloc((size_t)k + 1);
    sum[k] = '\0';
    while (i > 0 || j > 0 || carry > 0) {
        if (i > 0) carry += a[--i] - '0';
        if (j > 0) carry += b[--j] - '0';
        sum[--k] = (char)('0' + carry % 10);
        carry /= 10;
    }
    memmove(sum, sum + k, strlen(sum + k) + 1); /* k is 1 if there was no final carry */
    free(a);
    return sum;
}

char *multiply(const char *num1, const char *num2) {
    if (*num1 == '0' || *num2 == '0') return copy_str("0");
    char *total = copy_str("");
    for (const char *digit = num2; *digit; digit++) {
        StrBuf shifted = {0}; /* total * 10 */
        sb_str(&shifted, total);
        if (*total) sb_char(&shifted, '0');
        free(total);
        total = sb_take(&shifted);
        for (int times = *digit - '0'; times > 0; times--) total = add(total, num1);
    }
    return total;
}
//// v2
char *multiply(const char *num1, const char *num2) {
    int m = (int)strlen(num1), n = (int)strlen(num2);
    int *pos = xcalloc((size_t)(m + n), sizeof *pos);
    for (int i = m - 1; i >= 0; i--) {
        for (int j = n - 1; j >= 0; j--) {
            int sum = (num1[i] - '0') * (num2[j] - '0') + pos[i + j + 1];
            pos[i + j + 1] = sum % 10;
            pos[i + j] += sum / 10;
        }
    }
    StrBuf out = {0};
    for (int i = 0; i < m + n; i++) {
        if (out.len > 0 || pos[i] != 0 || i == m + n - 1) sb_char(&out, (char)('0' + pos[i])); /* skip leading zeros */
    }
    free(pos);
    return sb_take(&out);
}
//// test
TEST(multiplies) {
    CHECK_STR_FREE("6", multiply("2", "3"));
    CHECK_STR_FREE("56088", multiply("123", "456"));
    CHECK_STR_FREE("0", multiply("0", "52"));
    CHECK_STR_FREE("998001", multiply("999", "999"));
    CHECK_STR_FREE("1200", multiply("12", "100"));
}
