//// h
/*
 * A bucket can stand on each '.' and feeds the hamsters 'H' directly beside it. Returns the fewest buckets that feed all
 * hamsters, or -1.
 */
int minimum_buckets(const char *hamsters);
//// v1
int minimum_buckets(const char *hamsters) {
    StrBuf bordered = {0}; /* a border is like a hamster */
    sb_char(&bordered, 'H');
    sb_str(&bordered, hamsters);
    sb_char(&bordered, 'H');
    char *text = sb_take(&bordered);
    bool possible = strstr(text, "HHH") == NULL;
    free(text);
    if (!possible) return -1;
    int buckets = 0;
    for (const char *c = hamsters; *c; c++) {
        if (*c != 'H') continue;
        buckets++;
        if (strncmp(c, "H.H", 3) == 0) c += 2; /* one bucket for two */
    }
    return buckets;
}
//// v2
int minimum_buckets(const char *hamsters) {
    int buckets = 0, n = (int)strlen(hamsters);
    for (int i = 0; i < n; i++) {
        if (hamsters[i] == '.') continue;
        if (hamsters[i + 1] == '.') i += 2; /* also feeds a hamster at i + 2 */
        else if (i == 0 || hamsters[i - 1] == 'H') return -1;
        buckets++;
    }
    return buckets;
}
//// sub
Replace these patterns by B. => Count each of these patterns as one bucket, B.
**String replacement.** => **String search.**
Replacing `H.H` from left to right finds => Taking each `H.H` from left to right together finds
the changed string => the text with a hamster added on both sides
//// test
TEST(examples) {
    CHECK_INT(2, minimum_buckets("H..H"));
    CHECK_INT(1, minimum_buckets(".H.H."));
    CHECK_INT(-1, minimum_buckets(".HHH."));
    CHECK_INT(-1, minimum_buckets("H"));
    CHECK_INT(0, minimum_buckets("..."));
    CHECK_INT(3, minimum_buckets(".HH.H.H.H.."));
}
