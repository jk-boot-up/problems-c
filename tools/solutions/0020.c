//// h
/* Returns whether every bracket in s is closed by the right one, in the right order. */
bool is_valid(const char *s);
//// v1
bool is_valid(const char *s) {
    char *left = copy_str(s);
    size_t before;
    do { /* one pass deletes the pairs that are next to each other */
        before = strlen(left);
        size_t k = 0;
        for (size_t i = 0; i < before; ) {
            char a = left[i], b = left[i + 1];
            if ((a == '(' && b == ')') || (a == '[' && b == ']') || (a == '{' && b == '}')) i += 2;
            else left[k++] = left[i++];
        }
        left[k] = '\0';
    } while (strlen(left) < before);
    bool empty = *left == '\0';
    free(left);
    return empty;
}
//// v2
bool is_valid(const char *s) {
    char *stack = xmalloc(strlen(s) + 1); /* the closers we still expect */
    int top = 0;
    bool ok = true;
    for (; *s && ok; s++) {
        switch (*s) {
            case '(': stack[top++] = ')'; break;
            case '[': stack[top++] = ']'; break;
            case '{': stack[top++] = '}'; break;
            default: ok = top > 0 && stack[--top] == *s;
        }
    }
    free(stack);
    return ok && top == 0;
}
//// test
TEST(checks) {
    CHECK(is_valid("()[]{}"));
    CHECK(!is_valid("(]"));
    CHECK(is_valid("([])"));
    CHECK(!is_valid("([)]"));
    CHECK(!is_valid("((("));
    CHECK(!is_valid(")"));
    CHECK(is_valid("{[]}"));
}
