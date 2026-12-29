//// h
/* Returns the length of the longest balanced substring of s, which holds only '(' and ')'. */
int longest_valid_parentheses(const char *s);
//// v1
int longest_valid_parentheses(const char *s) {
    Vec stack = {0}; /* open brackets, above the last index that no substring can cross */
    vec_push(&stack, -1);
    int best = 0;
    for (int i = 0; s[i]; i++) {
        if (s[i] == '(') {
            vec_push(&stack, i);
        } else {
            vec_pop(&stack);
            if (stack.len == 0) vec_push(&stack, i);
            else best = imax(best, i - vec_top(&stack));
        }
    }
    vec_free(&stack);
    return best;
}
//// v2
static int scan(const char *s, int n, int from, int step) {
    int open = 0, close = 0, best = 0;
    for (int i = from; i >= 0 && i < n; i += step) {
        if (s[i] == '(') open++;
        else close++;
        if (open == close) best = imax(best, 2 * open);
        if (step * (close - open) > 0) open = close = 0;
    }
    return best;
}

int longest_valid_parentheses(const char *s) {
    int n = (int)strlen(s);
    return imax(scan(s, n, 0, 1), scan(s, n, n - 1, -1));
}
//// test
TEST(lengths) {
    CHECK_INT(2, longest_valid_parentheses("(()"));
    CHECK_INT(4, longest_valid_parentheses(")()())"));
    CHECK_INT(0, longest_valid_parentheses(""));
    CHECK_INT(2, longest_valid_parentheses("()(()"));
    CHECK_INT(6, longest_valid_parentheses("()(())"));
}
