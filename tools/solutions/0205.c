//// h
/* Returns whether replacing characters one for one turns s into t (of the same length). */
bool is_isomorphic(const char *s, const char *t);
//// v1
bool is_isomorphic(const char *s, const char *t) {
    for (int i = 0; s[i]; i++) {
        if (strchr(s, s[i]) - s != strchr(t, t[i]) - t) return false;
    }
    return true;
}
//// v2
bool is_isomorphic(const char *s, const char *t) {
    unsigned char s_to_t[256] = {0}, t_to_s[256] = {0};
    for (; *s; s++, t++) {
        unsigned char a = (unsigned char)*s, b = (unsigned char)*t;
        if (s_to_t[a] == 0 && t_to_s[b] == 0) {
            s_to_t[a] = b;
            t_to_s[b] = a;
        } else if (s_to_t[a] != b || t_to_s[b] != a) {
            return false;
        }
    }
    return true;
}
//// sub
`indexOf` finds this position without any map. => `strchr` finds this position without any map.
`indexOf` is only slow => `strchr` is only slow
//// test
TEST(checks) {
    CHECK(is_isomorphic("egg", "add"));
    CHECK(!is_isomorphic("foo", "bar"));
    CHECK(is_isomorphic("paper", "title"));
    CHECK(!is_isomorphic("badc", "baba"));
    CHECK(!is_isomorphic("ab", "aa"));
}
