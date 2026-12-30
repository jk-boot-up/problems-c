//// h
/* Returns whether some substring of s2 is a rearrangement of s1 (lowercase letters). */
bool check_inclusion(const char *s1, const char *s2);
//// v1
bool check_inclusion(const char *s1, const char *s2) {
    int k = (int)strlen(s1), n = (int)strlen(s2);
    char *rest = xmalloc((size_t)k + 1); /* the letters of s1 not found yet */
    bool found = false;
    for (int start = 0; start + k <= n && !found; start++) {
        strcpy(rest, s1);
        for (int i = start; *rest; i++) {
            char *same = strchr(rest, s2[i]);
            if (!same) break;
            memmove(same, same + 1, strlen(same)); /* with the '\0' at the end */
        }
        found = *rest == '\0';
    }
    free(rest);
    return found;
}
//// v2
/* Applies delta to need[c] and returns the change in the number of zero entries. */
static int update(int *need, int c, int delta) {
    int before = need[c] == 0;
    need[c] += delta;
    return (need[c] == 0) - before;
}

bool check_inclusion(const char *s1, const char *s2) {
    int k = (int)strlen(s1), need[26] = {0}, zero = 0;
    for (int i = 0; i < k; i++) need[s1[i] - 'a']++;
    for (int c = 0; c < 26; c++) zero += need[c] == 0;
    for (int i = 0; s2[i]; i++) {
        zero += update(need, s2[i] - 'a', -1);
        if (i >= k) zero += update(need, s2[i - k] - 'a', +1);
        if (zero == 26) return true;
    }
    return false;
}
//// test
TEST(checks) {
    CHECK(check_inclusion("ab", "eidbaooo"));
    CHECK(!check_inclusion("ab", "eidboaoo"));
    CHECK(check_inclusion("adc", "dcda"));
    CHECK(!check_inclusion("abc", "ab"));
}
