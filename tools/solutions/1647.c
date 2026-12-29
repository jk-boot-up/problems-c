//// h
/* Returns the fewest letters to delete from s so that no two letters occur equally often. */
int min_deletions(const char *s);
//// v1
int min_deletions(const char *s) {
    int count[26] = {0}, deletions = 0;
    for (; *s; s++) count[*s - 'a']++;
    HashMap used = {0};
    for (int i = 0; i < 26; i++) {
        for (int f = count[i]; f > 0 && !map_add(&used, f); f--) deletions++;
    }
    map_free(&used);
    return deletions;
}
//// v2
int min_deletions(const char *s) {
    int count[26] = {0}, deletions = 0, limit = INT_MAX;
    for (; *s; s++) count[*s - 'a']++;
    sort_ints(count, 26);
    for (int i = 25; i >= 0; i--) {
        int keep = imin(count[i], limit);
        deletions += count[i] - keep;
        limit = imax(0, keep - 1);
    }
    return deletions;
}
//// test
TEST(examples) {
    CHECK_INT(0, min_deletions("aab"));
    CHECK_INT(2, min_deletions("aaabbbcc"));
    CHECK_INT(2, min_deletions("ceabaacb"));
    CHECK_INT(3, min_deletions("abcd"));
}
