//// h
/* Term 1 is "1"; each next term reads the previous one aloud. Returns term n; the caller frees it. */
char *count_and_say(int n);
//// v1
char *count_and_say(int n) {
    if (n == 1) return copy_str("1");
    char *before = count_and_say(n - 1);
    StrBuf out = {0};
    for (const char *s = before; *s;) {
        char digit[] = {*s, '\0'};
        int run = (int)strspn(s, digit); /* length of the beginning that consists only of this digit */
        sb_int(&out, run);
        sb_char(&out, *s);
        s += run;
    }
    free(before);
    return sb_take(&out);
}
//// v2
char *count_and_say(int n) {
    char *term = copy_str("1");
    for (int k = 1; k < n; k++) {
        StrBuf next = {0};
        for (int i = 0, j = 0; term[i]; i = j) {
            while (term[j] == term[i]) j++;
            sb_int(&next, j - i);
            sb_char(&next, term[i]);
        }
        free(term);
        term = sb_take(&next);
    }
    return term;
}
//// sub
Recursion and pattern matching => Recursion and strspn
split it into runs with a regular expression. => split it into runs with `strspn`.
**Regular expression.** The pattern `(.)\1*` matches one character and all following equal ones. Each match is replaced by its length and its character. => **Library function.** `strspn(s, set)` returns the length of the beginning of `s` that contains only characters of `set`. With the current digit as the set, this is the length of the run. Its length and its digit are appended to the new term.
calls the method for term => calls the function for term
//// test
TEST(terms) {
    const char *terms[] = {"1", "11", "21", "1211", "111221", "312211"};
    for (int n = 1; n <= 6; n++) CHECK_STR_FREE(terms[n - 1], count_and_say(n));
}
