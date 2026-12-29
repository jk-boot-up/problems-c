//// h
/* Compares versions such as "1.10.3" and returns -1, 0 or 1. Missing revisions count as 0. */
int compare_version(const char *version1, const char *version2);
//// v1
static Vec split(const char *version) {
    Vec parts = {0};
    while (true) {
        char *end;
        vec_push(&parts, (int)strtol(version, &end, 10));
        if (!*end) return parts;
        version = end + 1; /* behind the point */
    }
}

int compare_version(const char *version1, const char *version2) {
    Vec a = split(version1), b = split(version2);
    int result = 0;
    for (int i = 0; i < imax(a.len, b.len) && result == 0; i++) {
        int x = i < a.len ? a.data[i] : 0, y = i < b.len ? b.data[i] : 0;
        result = cmp_int(&x, &y);
    }
    vec_free(&a);
    vec_free(&b);
    return result;
}
//// v2
/* Reads the next revision (0 at the end) and moves the text behind it and its point. */
static int next_revision(const char **version) {
    int value = 0;
    const char *s = *version;
    for (; *s && *s != '.'; s++) value = value * 10 + (*s - '0');
    *version = *s ? s + 1 : s;
    return value;
}

int compare_version(const char *version1, const char *version2) {
    while (*version1 || *version2) {
        int a = next_revision(&version1), b = next_revision(&version2);
        if (a != b) return a < b ? -1 : 1;
    }
    return 0;
}
//// sub
**Library split.** Missing parts count as 0. The point has a special meaning in regular expressions and must be escaped. => **Lists of numbers.** `strtol` converts a part and also reports where the number ends; the next part starts behind the point there. Missing parts count as 0.
//// test
TEST(compares) {
    CHECK_INT(-1, compare_version("1.2", "1.10"));
    CHECK_INT(0, compare_version("1.01", "1.001"));
    CHECK_INT(0, compare_version("1.0", "1.0.0.0"));
    CHECK_INT(-1, compare_version("0.1", "1.1"));
    CHECK_INT(1, compare_version("1.0.1", "1"));
}
