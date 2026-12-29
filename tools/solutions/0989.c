//// h
/* num holds the n digits of a number. Returns the digits of this number plus k >= 0. The caller frees them. */
Vec add_to_array_form(const int *num, int n, int k);
//// v1
enum { BASE = 1000000000 };

Vec add_to_array_form(const int *num, int n, int k) {
    Vec blocks = {0}; /* the number in base 10^9, lowest block first */
    for (int end = n; end > 0; end -= 9) {
        int block = 0;
        for (int i = imax(0, end - 9); i < end; i++) block = 10 * block + num[i];
        vec_push(&blocks, block);
    }
    long long carry = k;
    for (int i = 0; carry > 0; i++) {
        if (i == blocks.len) vec_push(&blocks, 0);
        carry += blocks.data[i];
        blocks.data[i] = (int)(carry % BASE);
        carry /= BASE;
    }
    Vec out = {0};
    for (int i = blocks.len - 1; i >= 0; i--) {
        char digits[12];
        snprintf(digits, sizeof digits, i == blocks.len - 1 ? "%d" : "%09d", blocks.data[i]);
        for (const char *d = digits; *d; d++) vec_push(&out, *d - '0');
    }
    vec_free(&blocks);
    return out;
}
//// v2
Vec add_to_array_form(const int *num, int n, int k) {
    Vec out = {0};
    for (int i = n - 1; i >= 0 || k > 0; i--) {
        if (i >= 0) k += num[i];
        vec_push(&out, k % 10);
        k /= 10;
    }
    for (int l = 0, r = out.len - 1; l < r; l++, r--) swap_int(&out.data[l], &out.data[r]);
    return out;
}
//// sub
Large integers => Blocks of nine digits
Convert to a BigInteger, add, and split it into digits. => Pack nine digits into each `int`, add, and split the blocks into digits again.
**Library class.** Converting between decimal text and `BigInteger` is the expensive part. => **Large base.** C has no library type for numbers of any length, so the number is stored in base 1,000,000,000. The addition itself then changes only the last blocks, as long as there is a carry; packing and unpacking is the expensive part.
* Time: **O(n²)** — conversion of a long number in both directions. => * Time: **O(n)** — conversion in both directions.
* Space: **O(n)** — text and number. => * Space: **O(n)** — the blocks.
Join the digits to a text. => Take the digits together, nine at a time.
becomes a large integer. => is stored in blocks of nine digits.
//// test
TEST(examples) {
    CHECK_VEC("[1,2,3,4]", add_to_array_form(INTS(1, 2, 0, 0), 34));
    CHECK_VEC("[4,5,5]", add_to_array_form(INTS(2, 7, 4), 181));
    CHECK_VEC("[1,0,2,1]", add_to_array_form(INTS(2, 1, 5), 806));
    CHECK_VEC("[1,0,0,0,0]", add_to_array_form(INTS(0), 10000));
    CHECK_VEC("[1,0,0,0,0,0,0,0,0,0,2]", add_to_array_form(INTS(9, 9, 9, 9, 9, 9, 9, 9, 9, 9), 3));
}
