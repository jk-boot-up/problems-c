//// h
/* Returns whether typed can come from typing the name if some keys were pressed too long and repeated their character. */
bool is_long_pressed_name(const char *name, const char *typed);
//// v1
/* Returns the groups {character, length} of the text and stores their number. The caller frees them. */
static int (*groups(const char *s, int *count))[2] {
    int (*out)[2] = xmalloc((strlen(s) + 1) * sizeof *out);
    *count = 0;
    for (int i = 0; s[i]; i++) {
        if (i == 0 || s[i] != s[i - 1]) {
            out[*count][0] = s[i];
            out[(*count)++][1] = 0;
        }
        out[*count - 1][1]++;
    }
    return out;
}

bool is_long_pressed_name(const char *name, const char *typed) {
    int m, n, (*a)[2] = groups(name, &m), (*b)[2] = groups(typed, &n);
    bool fits = m == n;
    for (int i = 0; i < m && fits; i++) fits = a[i][0] == b[i][0] && a[i][1] <= b[i][1];
    free(a);
    free(b);
    return fits;
}
//// v2
bool is_long_pressed_name(const char *name, const char *typed) {
    for (int j = 0; typed[j]; j++) {
        if (*name == typed[j]) name++;
        else if (j == 0 || typed[j] != typed[j - 1]) return false;
    }
    return !*name;
}
//// test
TEST(examples) {
    CHECK(is_long_pressed_name("alex", "aaleex"));
    CHECK(!is_long_pressed_name("saeed", "ssaaedd"));
    CHECK(is_long_pressed_name("aab", "aaabb"));
    CHECK(!is_long_pressed_name("alex", "aaleexa"));
    CHECK(!is_long_pressed_name("alexd", "ale"));
}
