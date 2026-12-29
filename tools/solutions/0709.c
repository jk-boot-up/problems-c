//// h
/* Returns a copy of s in which all capital letters are small ones; the caller frees it. */
char *to_lower_case(const char *s);
//// v1
char *to_lower_case(const char *s) {
    const char *large = "ABCDEFGHIJKLMNOPQRSTUVWXYZ", *small = "abcdefghijklmnopqrstuvwxyz";
    StrBuf out = {0};
    for (; *s; s++) {
        const char *found = strchr(large, *s);
        sb_char(&out, found ? small[found - large] : *s);
    }
    return sb_take(&out);
}
//// v2
char *to_lower_case(const char *s) {
    char *a = copy_str(s);
    for (char *c = a; *c; c++) {
        if (*c >= 'A' && *c <= 'Z') *c = (char)(*c + ('a' - 'A'));
    }
    return a;
}
//// test
TEST(lowers) {
    CHECK_STR_FREE("hello", to_lower_case("Hello"));
    CHECK_STR_FREE("here", to_lower_case("here"));
    CHECK_STR_FREE("lovely", to_lower_case("LOVELY"));
    CHECK_STR_FREE("a1-z", to_lower_case("A1-Z"));
}
