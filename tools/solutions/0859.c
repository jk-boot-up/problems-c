//// h
/* Returns whether swapping the letters at exactly two different indices of s gives goal. */
bool buddy_strings(const char *s, const char *goal);
//// v1
static void swap(char *a, char *b) {
    char old = *a;
    *a = *b;
    *b = old;
}

bool buddy_strings(const char *s, const char *goal) {
    char *text = copy_str(s);
    bool found = false;
    for (int i = 0; text[i] && !found; i++) {
        for (int j = i + 1; text[j] && !found; j++) {
            swap(&text[i], &text[j]);
            found = strcmp(text, goal) == 0;
            swap(&text[i], &text[j]);
        }
    }
    free(text);
    return found;
}
//// v2
bool buddy_strings(const char *s, const char *goal) {
    if (strlen(s) != strlen(goal)) return false;
    int first = -1, different = 0, seen = 0;
    bool twice = false; /* whether some letter occurs twice */
    for (int i = 0; s[i]; i++) {
        int bit = 1 << (s[i] - 'a');
        twice |= (seen & bit) != 0;
        seen |= bit;
        if (s[i] == goal[i]) continue;
        if (++different == 1) first = i;
        else if (different > 2 || s[i] != goal[first] || s[first] != goal[i]) return false;
    }
    return different == 2 || (different == 0 && twice);
}
//// test
TEST(examples) {
    CHECK(buddy_strings("ab", "ba"));
    CHECK(!buddy_strings("ab", "ab"));
    CHECK(buddy_strings("aa", "aa"));
    CHECK(!buddy_strings("abc", "abd"));
    CHECK(!buddy_strings("abcd", "badc"));
    CHECK(!buddy_strings("a", "ab"));
}
