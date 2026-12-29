//// h
/* Each '#' is a press of the backspace key. Returns whether typing both texts gives the same result. */
bool backspace_compare(const char *s, const char *t);
//// v1
static char *typed(const char *text) {
    StrBuf out = {0};
    for (; *text; text++) {
        if (*text != '#') sb_char(&out, *text);
        else if (out.len > 0) out.len--;
    }
    return sb_take(&out);
}

bool backspace_compare(const char *s, const char *t) {
    char *a = typed(s), *b = typed(t);
    bool same = strcmp(a, b) == 0;
    free(a);
    free(b);
    return same;
}
//// v2
/* Index of the next character (from the right) that survives the backspaces, or -1. */
static int next_valid(const char *s, int i) {
    for (int skip = 0; i >= 0; i--) {
        if (s[i] == '#') skip++;
        else if (skip > 0) skip--;
        else break;
    }
    return i;
}

bool backspace_compare(const char *s, const char *t) {
    int i = (int)strlen(s) - 1, j = (int)strlen(t) - 1;
    while (true) {
        i = next_valid(s, i);
        j = next_valid(t, j);
        if (i < 0 || j < 0) return i < 0 && j < 0;
        if (s[i--] != t[j--]) return false;
    }
}
//// test
TEST(compares) {
    CHECK(backspace_compare("ab#c", "ad#c"));
    CHECK(backspace_compare("ab##", "c#d#"));
    CHECK(!backspace_compare("a#c", "b"));
    CHECK(backspace_compare("bxj##tw", "bxo#j##tw"));
}
