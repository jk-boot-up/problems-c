//// h
/* Returns whether all 2^k texts of k zeros and ones are substrings of s, which consists of zeros and ones. */
bool has_all_codes(const char *s, int k);
//// v1
bool has_all_codes(const char *s, int k) {
    StrMap codes = {0};
    int n = (int)strlen(s);
    for (int i = 0; i + k <= n; i++) {
        char *code = copy_mem(s + i, k);
        smap_add(&codes, code);
        free(code);
    }
    bool all = codes.map.size == 1 << k;
    smap_free(&codes);
    return all;
}
//// v2
bool has_all_codes(const char *s, int k) {
    int n = (int)strlen(s), codes = 1 << k, missing = codes, window = 0;
    if (n - k + 1 < codes) return false;
    bool *seen = xcalloc((size_t)codes, sizeof *seen);
    for (int i = 0; i < n && missing > 0; i++) {
        window = (window << 1 | (s[i] - '0')) & (codes - 1);
        if (i < k - 1 || seen[window]) continue;
        seen[window] = true;
        missing--;
    }
    free(seen);
    return missing == 0;
}
//// test
TEST(examples) {
    CHECK(has_all_codes("00110110", 2));
    CHECK(has_all_codes("0110", 1));
    CHECK(!has_all_codes("0110", 2));
    CHECK(!has_all_codes("0", 20));
    CHECK(!has_all_codes("0000000000", 3));
}
