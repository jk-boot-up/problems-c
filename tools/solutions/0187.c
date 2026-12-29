//// h
/* Returns all parts of 10 letters that occur more than once in s, a text of A, C, G and T. */
StrVec find_repeated_dna_sequences(const char *s);
//// v1
StrVec find_repeated_dna_sequences(const char *s) {
    StrMap seen = {0}, reported = {0};
    StrVec out = {0};
    int n = (int)strlen(s);
    for (int i = 0; i + 10 <= n; i++) {
        char *part = copy_mem(s + i, 10);
        if (!smap_add(&seen, part) && smap_add(&reported, part)) strvec_push(&out, part);
        else free(part);
    }
    smap_free(&seen);
    smap_free(&reported);
    return out;
}
//// v2
StrVec find_repeated_dna_sequences(const char *s) {
    static const int CODE[128] = {['A'] = 0, ['C'] = 1, ['G'] = 2, ['T'] = 3};
    HashMap seen = {0}, reported = {0};
    StrVec out = {0};
    int window = 0;
    for (int i = 0; s[i]; i++) {
        window = (window << 2 | CODE[(int)s[i]]) & ((1 << 20) - 1); /* the last 10 letters, 2 bits each */
        if (i >= 9 && !map_add(&seen, window) && map_add(&reported, window)) strvec_push(&out, copy_mem(s + i - 9, 10));
    }
    map_free(&seen);
    map_free(&reported);
    return out;
}
//// test
TEST(examples) {
    CHECK_STRVEC("[AAAAACCCCC,CCCCCAAAAA]", find_repeated_dna_sequences("AAAAACCCCCAAAAACCCCCCAAAAAGGGTTT"));
    CHECK_STRVEC("[AAAAAAAAAA]", find_repeated_dna_sequences("AAAAAAAAAAAAA"));
    CHECK_STRVEC("[]", find_repeated_dna_sequences("ACGT"));
    CHECK_STRVEC("[]", find_repeated_dna_sequences("ACGTACGTAC"));
}
