//// h
/*
 * s is a valid row of parentheses. Splits it into as many valid parts as possible and drops the outer pair of each part. The
 * caller frees the result.
 */
char *remove_outer_parentheses(const char *s);
//// v1
char *remove_outer_parentheses(const char *s) {
    StrBuf out = {0};
    for (int from = 0, i = 0, balance = 0; s[i]; i++) {
        balance += s[i] == '(' ? 1 : -1;
        if (balance > 0) continue;
        sb_mem(&out, s + from + 1, i - from - 1);
        from = i + 1;
    }
    return sb_take(&out);
}
//// v2
char *remove_outer_parentheses(const char *s) {
    StrBuf out = {0};
    int depth = 0;
    for (; *s; s++) {
        if (*s == ')') depth--;
        if (depth > 0) sb_char(&out, *s);
        if (*s == '(') depth++;
    }
    return sb_take(&out);
}
//// test
TEST(examples) {
    CHECK_STR_FREE("()()()", remove_outer_parentheses("(()())(())"));
    CHECK_STR_FREE("()()()()(())", remove_outer_parentheses("(()())(())(()(()))"));
    CHECK_STR_FREE("", remove_outer_parentheses("()()"));
}
