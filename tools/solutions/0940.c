//// h
/* Returns the number of different subsequences of s that are not empty, modulo 1,000,000,007. */
int distinct_subseq_ii(const char *s);
//// v1
int distinct_subseq_ii(const char *s) {
    StrMap all = {0};
    smap_add(&all, "");
    for (; *s; s++) {
        StrVec longer = {0};
        for (MapEntry *e = NULL; (e = smap_next(&all, e));) {
            StrBuf text = {0};
            sb_str(&text, e->str);
            sb_char(&text, *s);
            strvec_push(&longer, sb_take(&text));
        }
        for (int i = 0; i < longer.len; i++) smap_add(&all, longer.data[i]);
        strvec_free(&longer);
    }
    int count = all.map.size - 1;
    smap_free(&all);
    return count % 1000000007;
}
//// v2
int distinct_subseq_ii(const char *s) {
    const int mod = 1000000007;
    long long ends[26] = {0}, total = 0; /* ends: number of subsequences by their last letter */
    for (; *s; s++) {
        long long now = (total + 1) % mod;
        total = (total + now - ends[*s - 'a'] + mod) % mod;
        ends[*s - 'a'] = now;
    }
    return (int)total;
}
//// test
TEST(examples) {
    CHECK_INT(7, distinct_subseq_ii("abc"));
    CHECK_INT(6, distinct_subseq_ii("aba"));
    CHECK_INT(3, distinct_subseq_ii("aaa"));
}
