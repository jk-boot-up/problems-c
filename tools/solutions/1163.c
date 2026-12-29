//// h
/* Returns the substring of s that is last in alphabetical order. It is an end of s, so the result points into s. */
const char *last_substring(const char *s);
//// v1
const char *last_substring(const char *s) {
    const char *best = s;
    for (const char *start = s; *start; start++) {
        if (strcmp(start, best) > 0) best = start;
    }
    return best;
}
//// v2
const char *last_substring(const char *s) {
    int n = (int)strlen(s), best = 0, next = 1, same = 0;
    while (next + same < n) {
        char a = s[best + same], b = s[next + same];
        if (a == b) {
            same++;
            continue;
        }
        if (a > b) {
            next += same + 1;
        } else {
            best = imax(best + same + 1, next);
            next = best + 1;
        }
        same = 0;
    }
    return s + best;
}
//// test
TEST(examples) {
    CHECK_STR("bab", last_substring("abab"));
    CHECK_STR("tcode", last_substring("leetcode"));
    CHECK_STR("zz", last_substring("azbzz"));
    CHECK_STR("aaaa", last_substring("aaaa"));
    CHECK_STR("cb", last_substring("cacacb"));
}
