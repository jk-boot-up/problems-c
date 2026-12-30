//// h
/* s holds '(', ')' and '*', which may be either bracket or nothing. Returns whether the brackets can be balanced. */
bool check_valid_string(const char *s);
//// v1
bool check_valid_string(const char *s) {
    size_t bytes = (strlen(s) + 2) * sizeof(bool);
    int n = (int)strlen(s);
    bool *possible = xmalloc(bytes), *next = xmalloc(bytes); /* possible[k]: k brackets can be open */
    memset(possible, 0, bytes);
    possible[0] = true;
    for (; *s; s++) {
        memset(next, 0, bytes);
        for (int open = 0; open <= n; open++) {
            if (!possible[open]) continue;
            if (*s != ')') next[open + 1] = true;
            if (*s != '(' && open > 0) next[open - 1] = true;
            if (*s == '*') next[open] = true;
        }
        memcpy(possible, next, bytes);
    }
    bool ok = possible[0];
    free(possible);
    free(next);
    return ok;
}
//// v2
bool check_valid_string(const char *s) {
    int lo = 0, hi = 0; /* fewest and most brackets that can be open */
    for (; *s; s++) {
        lo += *s == '(' ? 1 : -1;
        hi += *s == ')' ? -1 : 1;
        if (hi < 0) return false;
        lo = imax(lo, 0);
    }
    return lo == 0;
}
//// test
TEST(checks) {
    CHECK(check_valid_string("()"));
    CHECK(check_valid_string("(*)"));
    CHECK(check_valid_string("(*))"));
    CHECK(!check_valid_string(")("));
    CHECK(!check_valid_string("((*"));
    CHECK(check_valid_string("*"));
}
