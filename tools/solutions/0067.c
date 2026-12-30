//// h
/* Returns the sum of two binary numbers as a binary number. The caller frees it. */
char *add_binary(const char *a, const char *b);
//// v1
/* A large number: 32-bit words, the least significant one first; words beyond len are 0. */
typedef struct {
    uint32_t *words;
    int len;
} Big;

/* Reads a number in base 2; the words array has room for `room` words. */
static Big parse(const char *s, int room) {
    Big b = {xcalloc((size_t)room, sizeof(uint32_t)), 0};
    for (; *s; s++) { /* number = number * 2 + digit */
        uint32_t carry = (uint32_t)(*s - '0');
        for (int i = 0; i < b.len; i++) {
            uint32_t top = b.words[i] >> 31;
            b.words[i] = b.words[i] << 1 | carry;
            carry = top;
        }
        if (carry) b.words[b.len++] = carry;
    }
    return b;
}

char *add_binary(const char *a, const char *b) {
    int room = (int)(strlen(a) + strlen(b)) / 32 + 2;
    Big x = parse(a, room), y = parse(b, room);
    uint64_t carry = 0;
    for (int i = 0; i < room; i++) {
        carry += (uint64_t)x.words[i] + y.words[i];
        x.words[i] = (uint32_t)carry;
        carry >>= 32;
    }
    StrBuf out = {0};
    for (int bit = room * 32 - 1; bit >= 0; bit--) {
        int digit = x.words[bit / 32] >> (bit % 32) & 1;
        if (digit || out.len > 0 || bit == 0) sb_char(&out, (char)('0' + digit)); /* skip leading zeros */
    }
    free(x.words);
    free(y.words);
    return sb_take(&out);
}
//// v2
char *add_binary(const char *a, const char *b) {
    int i = (int)strlen(a), j = (int)strlen(b), k = imax(i, j) + 1, carry = 0;
    char *sum = xmalloc((size_t)k + 1);
    sum[k] = '\0';
    while (i > 0 || j > 0 || carry > 0) {
        if (i > 0) carry += a[--i] - '0';
        if (j > 0) carry += b[--j] - '0';
        sum[--k] = (char)('0' + carry % 2);
        carry /= 2;
    }
    memmove(sum, sum + k, strlen(sum + k) + 1); /* k is 1 if there was no final carry */
    return sum;
}
//// sub
**Library arithmetic.** `BigInteger` reads and writes any base. The texts can have 10,000 places, so `Integer.parseInt` would overflow. => **Big-number arithmetic.** The texts can have 10,000 places, too many for any integer type of C, so each number is an array of 32-bit words.
the library reads the text in groups and multiplies the whole number so far for each group. => every digit doubles the whole number read so far.
//// test
TEST(adds) {
    CHECK_STR_FREE("100", add_binary("11", "1"));
    CHECK_STR_FREE("10101", add_binary("1010", "1011"));
    CHECK_STR_FREE("0", add_binary("0", "0"));
    CHECK_STR_FREE("11110", add_binary("1111", "1111"));
}

TEST(longer_than_any_integer) {
    char a[101], expected[102];
    memset(a, '1', 100);
    a[100] = '\0';
    memset(expected, '0', 101); /* 111...1 + 1 = 1000...0 */
    expected[0] = '1';
    expected[101] = '\0';
    CHECK_STR_FREE(expected, add_binary(a, "1"));
}
