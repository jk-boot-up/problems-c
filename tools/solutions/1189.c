//// h
/* Returns how often the word "balloon" can be formed from the small letters of text, each used once. */
int max_number_of_balloons(const char *text);
//// v1
int max_number_of_balloons(const char *text) {
    char *letters = copy_str(text);
    int used = 0;
    while (true) {
        char *found = strchr(letters, "balloon"[used % 7]);
        if (!found) break;
        memmove(found, found + 1, strlen(found)); /* with the '\0' at the end */
        used++;
    }
    free(letters);
    return used / 7;
}
//// v2
int max_number_of_balloons(const char *text) {
    int c[26] = {0};
    for (; *text; text++) c[*text - 'a']++;
    int once = imin(c['b' - 'a'], imin(c['a' - 'a'], c['n' - 'a']));
    int twice = imin(c['l' - 'a'], c['o' - 'a']);
    return imin(once, twice / 2);
}
//// sub
`indexOf` searches each letter. => A linear search finds each letter.
//// test
TEST(counts) {
    CHECK_INT(1, max_number_of_balloons("nlaebolko"));
    CHECK_INT(2, max_number_of_balloons("loonbalxballpoon"));
    CHECK_INT(0, max_number_of_balloons("leetcode"));
}
