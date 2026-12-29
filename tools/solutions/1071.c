//// h
/* Returns the longest text that gives both strings when it is repeated, or "". The caller frees it. */
char *gcd_of_strings(const char *str1, const char *str2);
//// v1
/* Returns whether repeating the first `length` characters of part gives text. */
static bool divides(const char *part, int length, const char *text) {
    int n = (int)strlen(text);
    if (n % length != 0) return false;
    StrBuf repeated = {0};
    while (repeated.len < n) sb_mem(&repeated, part, length);
    bool same = strcmp(repeated.data, text) == 0;
    free(repeated.data);
    return same;
}

char *gcd_of_strings(const char *str1, const char *str2) {
    for (int length = imin((int)strlen(str1), (int)strlen(str2)); length > 0; length--) {
        if (divides(str1, length, str1) && divides(str1, length, str2)) return copy_mem(str1, length);
    }
    return copy_str("");
}
//// v2
static int gcd(int a, int b) {
    return b == 0 ? a : gcd(b, a % b);
}

static char *concat(const char *a, const char *b) {
    StrBuf both = {0};
    sb_str(&both, a);
    sb_str(&both, b);
    return sb_take(&both);
}

char *gcd_of_strings(const char *str1, const char *str2) {
    char *ab = concat(str1, str2), *ba = concat(str2, str1);
    bool same = strcmp(ab, ba) == 0;
    free(ab);
    free(ba);
    return same ? copy_mem(str1, gcd((int)strlen(str1), (int)strlen(str2))) : copy_str("");
}
//// test
TEST(divides) {
    CHECK_STR_FREE("ABC", gcd_of_strings("ABCABC", "ABC"));
    CHECK_STR_FREE("AB", gcd_of_strings("ABABAB", "ABAB"));
    CHECK_STR_FREE("", gcd_of_strings("LEET", "CODE"));
}
