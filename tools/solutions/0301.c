//// h
/* Deletes as few parentheses as possible so that the rest is balanced. Returns all different results, in any order. */
StrVec remove_invalid_parentheses(const char *s);
//// v1
static bool valid(const char *s) {
    int depth = 0;
    for (; *s; s++) {
        if (*s == '(') depth++;
        else if (*s == ')' && --depth < 0) return false;
    }
    return depth == 0;
}

/* Returns a copy of s without the character at i. */
static char *without(const char *s, int i) {
    char *copy = copy_str(s);
    memmove(copy + i, copy + i + 1, strlen(s) - (size_t)i);
    return copy;
}

StrVec remove_invalid_parentheses(const char *s) {
    StrMap seen = {0};
    StrVec level = {0}, out = {0};
    smap_add(&seen, s);
    strvec_push(&level, copy_str(s));
    while (true) {
        for (int k = 0; k < level.len; k++) {
            if (valid(level.data[k])) strvec_push(&out, copy_str(level.data[k]));
        }
        if (out.len > 0) break;
        StrVec next = {0};
        for (int k = 0; k < level.len; k++) {
            const char *t = level.data[k];
            for (int i = 0; t[i]; i++) {
                if (t[i] != '(' && t[i] != ')') continue;
                char *shorter = without(t, i);
                if (smap_add(&seen, shorter)) strvec_push(&next, shorter);
                else free(shorter);
            }
        }
        strvec_free(&level);
        level = next;
    }
    strvec_free(&level);
    smap_free(&seen);
    return out;
}
//// v2
static bool valid(const char *s) {
    int depth = 0;
    for (; *s; s++) {
        if (*s == '(') depth++;
        else if (*s == ')' && --depth < 0) return false;
    }
    return depth == 0;
}

/* open and close: how many '(' and ')' still have to be deleted, from index start on. */
static void dfs(const char *s, int start, int open, int close, StrVec *out) {
    if (open == 0 && close == 0) {
        if (valid(s)) strvec_push(out, copy_str(s));
        return;
    }
    int n = (int)strlen(s);
    for (int i = start; i < n && open + close <= n - i; i++) {
        if (i > start && s[i] == s[i - 1]) continue; /* the same result as before */
        bool left = s[i] == '(' && open > 0, right = s[i] == ')' && close > 0;
        if (!left && !right) continue;
        char *shorter = copy_str(s);
        memmove(shorter + i, shorter + i + 1, (size_t)(n - i));
        dfs(shorter, i, open - left, close - right, out);
        free(shorter);
    }
}

StrVec remove_invalid_parentheses(const char *s) {
    int open = 0, close = 0;
    for (const char *c = s; *c; c++) {
        if (*c == '(') open++;
        else if (*c == ')' && open > 0) open--;
        else if (*c == ')') close++;
    }
    StrVec out = {0};
    dfs(s, 0, open, close, &out);
    return out;
}
//// test
TEST(examples) {
    CHECK_STRVEC_ANY("[(())(),()()()]", remove_invalid_parentheses("()())()"));
    CHECK_STRVEC_ANY("[(a())(),(a)()()]", remove_invalid_parentheses("(a)())()"));
    CHECK_STRVEC_ANY("[]", remove_invalid_parentheses(")(")); /* one empty text */
    CHECK_STRVEC_ANY("[x]", remove_invalid_parentheses("x("));
    CHECK_STRVEC_ANY("[()]", remove_invalid_parentheses("()"));
    CHECK_STRVEC_ANY("[(())]", remove_invalid_parentheses("((())"));
}
