//// h
/* Returns whether the letters of magazine are enough to write ransom_note. */
bool can_construct(const char *ransom_note, const char *magazine);
//// v1
bool can_construct(const char *ransom_note, const char *magazine) {
    char *letters = copy_str(magazine);
    bool enough = true;
    for (const char *c = ransom_note; *c && enough; c++) {
        char *at = strchr(letters, *c);
        enough = at != NULL;
        if (at) memmove(at, at + 1, strlen(at)); /* also moves the final '\0' */
    }
    free(letters);
    return enough;
}
//// v2
bool can_construct(const char *ransom_note, const char *magazine) {
    int count[26] = {0};
    for (; *magazine; magazine++) count[*magazine - 'a']++;
    for (; *ransom_note; ransom_note++) {
        if (--count[*ransom_note - 'a'] < 0) return false;
    }
    return true;
}
//// test
TEST(checks) {
    CHECK(!can_construct("a", "b"));
    CHECK(!can_construct("aa", "ab"));
    CHECK(can_construct("aa", "aab"));
    CHECK(can_construct("abc", "cbaxyz"));
}
