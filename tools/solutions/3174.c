//// h
/*
 * Deletes the first digit together with the closest letter on its left, until there is no digit left. The caller frees the
 * result.
 */
char *clear_digits(const char *s);
//// v1
char *clear_digits(const char *s) {
    char *text = copy_str(s), *digit;
    while (*(digit = text + strcspn(text, "0123456789"))) memmove(digit - 1, digit + 1, strlen(digit));
    return text;
}
//// v2
char *clear_digits(const char *s) {
    StrBuf letters = {0};
    for (; *s; s++) {
        if (isdigit((unsigned char)*s)) letters.len--;
        else sb_char(&letters, *s);
    }
    return sb_take(&letters);
}
//// test
TEST(examples) {
    CHECK_STR_FREE("abc", clear_digits("abc"));
    CHECK_STR_FREE("", clear_digits("cb34"));
    CHECK_STR_FREE("ae", clear_digits("ab1cd23e"));
}
