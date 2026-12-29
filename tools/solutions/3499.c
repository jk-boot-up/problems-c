//// h
/*
 * One trade turns a block of ones between two zeros into zeros, and then a block of zeros between two ones (the ends of s
 * count as ones) into ones. Returns the largest number of ones after at most one trade.
 */
int max_active_sections_after_trade(const char *s);
//// v1
int max_active_sections_after_trade(const char *s) {
    Vec gaps = {0}; /* lengths of the blocks of zeros */
    int zeros = 0, gain = 0;
    for (const char *c = s + strspn(s, "1"); *c; c += strspn(c, "1")) {
        int length = (int)strspn(c, "0");
        vec_push(&gaps, length);
        zeros += length;
        c += length;
    }
    for (int i = 1; i < gaps.len; i++) gain = imax(gain, gaps.data[i - 1] + gaps.data[i]);
    vec_free(&gaps);
    return (int)strlen(s) - zeros + gain;
}
//// v2
int max_active_sections_after_trade(const char *s) {
    int ones = 0, before = 0, gain = 0; /* before: length of the last block of zeros */
    for (int i = 0, j = 0; s[i]; i = j) {
        while (s[j] == s[i]) j++;
        if (s[i] == '1') {
            ones += j - i;
            continue;
        }
        if (before > 0) gain = imax(gain, before + j - i);
        before = j - i;
    }
    return ones + gain;
}
//// sub
Splitting at the ones gives the zero blocks; empty parts between neighbouring ones are ignored. => `strspn` gives the length of each block, first of the ones, which are skipped, then of the zeros.
**O(n)** — splitting and one pass. => **O(n)** — one pass over the string and one over the blocks.
//// test
TEST(examples) {
    CHECK_INT(1, max_active_sections_after_trade("01"));
    CHECK_INT(4, max_active_sections_after_trade("0100"));
    CHECK_INT(7, max_active_sections_after_trade("1000100"));
    CHECK_INT(4, max_active_sections_after_trade("01010"));
    CHECK_INT(0, max_active_sections_after_trade("000"));
}
