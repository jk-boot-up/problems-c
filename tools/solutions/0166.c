//// h
/* Returns the decimal form of a fraction; digits that repeat forever stand in brackets. The caller frees it. */
char *fraction_to_decimal(int numerator, int denominator);
//// v1
char *fraction_to_decimal(int numerator, int denominator) {
    long long a = llabs((long long)numerator), b = llabs((long long)denominator), rest = a % b;
    Vec remainders = {0}; /* the digit i results from the remainder i */
    StrBuf digits = {0}, out = {0};
    int start = 0;
    while (rest != 0) {
        for (start = 0; start < remainders.len && remainders.data[start] != rest;) start++;
        if (start < remainders.len) break;
        vec_push(&remainders, (int)rest);
        sb_char(&digits, (char)('0' + 10 * rest / b));
        rest = 10 * rest % b;
    }
    if (numerator != 0 && (numerator < 0) != (denominator < 0)) sb_char(&out, '-');
    sb_int(&out, a / b);
    if (digits.len > 0) sb_char(&out, '.');
    if (rest == 0) {
        sb_mem(&out, digits.data, digits.len);
    } else {
        sb_mem(&out, digits.data, start);
        sb_char(&out, '(');
        sb_mem(&out, digits.data + start, digits.len - start);
        sb_char(&out, ')');
    }
    vec_free(&remainders);
    free(digits.data);
    return sb_take(&out);
}
//// v2
char *fraction_to_decimal(int numerator, int denominator) {
    long long n = llabs((long long)numerator), d = llabs((long long)denominator), rest = n % d;
    StrBuf out = {0};
    HashMap seen_at = {0}; /* remainder -> position of its digit */
    if (numerator != 0 && (numerator < 0) != (denominator < 0)) sb_char(&out, '-');
    sb_int(&out, n / d);
    if (rest != 0) sb_char(&out, '.');
    while (rest != 0) {
        const long long *at = map_find(&seen_at, rest);
        if (at) {
            sb_str(&out, "()"); /* the first of these two places is needed for the '(' */
            memmove(out.data + *at + 1, out.data + *at, (size_t)(out.len - 2 - *at));
            out.data[*at] = '(';
            break;
        }
        map_put(&seen_at, rest, out.len);
        rest *= 10;
        sb_char(&out, (char)('0' + rest / d));
        rest %= d;
    }
    map_free(&seen_at);
    return sb_take(&out);
}
//// test
TEST(examples) {
    CHECK_STR_FREE("0.5", fraction_to_decimal(1, 2));
    CHECK_STR_FREE("2", fraction_to_decimal(2, 1));
    CHECK_STR_FREE("0.(012)", fraction_to_decimal(4, 333));
    CHECK_STR_FREE("0.1(6)", fraction_to_decimal(1, 6));
    CHECK_STR_FREE("-6.25", fraction_to_decimal(-50, 8));
    CHECK_STR_FREE("0", fraction_to_decimal(0, -5));
}

TEST(extremes) {
    CHECK_STR_FREE("0.0000000004656612873077392578125", fraction_to_decimal(-1, INT_MIN));
    CHECK_STR_FREE("2147483648", fraction_to_decimal(INT_MIN, -1));
}
