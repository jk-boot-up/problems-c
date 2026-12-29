//// h
/* letters is a sorted string. Returns its first letter that is larger than target, or its first letter if there is none. */
char next_greatest_letter(const char *letters, char target);
//// v1
char next_greatest_letter(const char *letters, char target) {
    for (const char *c = letters; *c; c++) {
        if (*c > target) return *c;
    }
    return letters[0];
}
//// v2
char next_greatest_letter(const char *letters, char target) {
    int n = (int)strlen(letters), lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (letters[mid] <= target) lo = mid + 1; else hi = mid;
    }
    return letters[lo % n];
}
//// test
TEST(examples) {
    CHECK_INT('c', next_greatest_letter("cfj", 'a'));
    CHECK_INT('f', next_greatest_letter("cfj", 'c'));
    CHECK_INT('x', next_greatest_letter("xxyy", 'z'));
}
