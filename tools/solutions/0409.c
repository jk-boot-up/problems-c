//// h
/* Returns the length of the longest palindrome that can be built from letters of s. Capital and small letters differ. */
int longest_palindrome(const char *s);
//// v1
int longest_palindrome(const char *s) {
    int count[128] = {0}, length = 0;
    bool odd = false;
    for (; *s; s++) count[(int)*s]++;
    for (int c = 0; c < 128; c++) {
        length += count[c] / 2 * 2;
        if (count[c] % 2 == 1) odd = true;
    }
    return length + odd; /* one single letter fits into the middle */
}
//// v2
int longest_palindrome(const char *s) {
    HashMap open = {0};
    int length = 0;
    for (; *s; s++) {
        if (map_add(&open, *s)) continue;
        map_remove(&open, *s);
        length += 2;
    }
    if (open.size > 0) length++;
    map_free(&open);
    return length;
}
//// test
TEST(length) {
    CHECK_INT(7, longest_palindrome("abccccdd"));
    CHECK_INT(1, longest_palindrome("a"));
    CHECK_INT(1, longest_palindrome("Aa"));
    CHECK_INT(2, longest_palindrome("bb"));
    CHECK_INT(3, longest_palindrome("ccc"));
    CHECK_INT(1, longest_palindrome("abc"));
    CHECK_INT(8, longest_palindrome("aabbccdd"));
}
