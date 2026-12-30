//// h
/* Returns every balanced text of n pairs of parentheses. The caller frees them. */
StrVec generate_parenthesis(int n);
//// v1
static bool balanced(const char *text, int length) {
    int open = 0;
    for (int i = 0; i < length; i++) {
        open += text[i] == '(' ? 1 : -1;
        if (open < 0) return false;
    }
    return open == 0;
}

static void build(char *text, int length, int i, StrVec *out) {
    if (i == length) {
        if (balanced(text, length)) strvec_push(out, copy_mem(text, length));
        return;
    }
    text[i] = '(';
    build(text, length, i + 1, out);
    text[i] = ')';
    build(text, length, i + 1, out);
}

StrVec generate_parenthesis(int n) {
    StrVec out = {0};
    char *text = xmalloc((size_t)(2 * n));
    build(text, 2 * n, 0, &out);
    free(text);
    return out;
}
//// v2
static void backtrack(int n, int open, int close, char *text, StrVec *out) {
    int length = open + close;
    if (length == 2 * n) {
        strvec_push(out, copy_mem(text, length));
        return;
    }
    if (open < n) {
        text[length] = '(';
        backtrack(n, open + 1, close, text, out);
    }
    if (close < open) {
        text[length] = ')';
        backtrack(n, open, close + 1, text, out);
    }
}

StrVec generate_parenthesis(int n) {
    StrVec out = {0};
    char *text = xmalloc((size_t)(2 * n));
    backtrack(n, 0, 0, text, &out);
    free(text);
    return out;
}
//// test
TEST(three) {
    CHECK_STRVEC("[((())),(()()),(())(),()(()),()()()]", generate_parenthesis(3));
}

TEST(one) {
    CHECK_STRVEC("[()]", generate_parenthesis(1));
}

TEST(catalan_count) {
    StrVec out = generate_parenthesis(8);
    CHECK_INT(1430, out.len);
    strvec_free(&out);
}
