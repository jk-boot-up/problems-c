//// h
/* Returns the fewest parentheses that must be added to s to make it valid. */
int min_add_to_make_valid(const char *s);
//// v1
int min_add_to_make_valid(const char *s) {
    char *stack = xmalloc(strlen(s) + 1); /* the brackets without a partner so far */
    int size = 0;
    for (; *s; s++) {
        if (*s == ')' && size > 0 && stack[size - 1] == '(') size--;
        else stack[size++] = *s;
    }
    free(stack);
    return size;
}
//// v2
int min_add_to_make_valid(const char *s) {
    int open = 0, added = 0;
    for (; *s; s++) {
        if (*s == '(') open++;
        else if (open > 0) open--;
        else added++;
    }
    return added + open;
}
//// test
TEST(examples) {
    CHECK_INT(1, min_add_to_make_valid("())"));
    CHECK_INT(3, min_add_to_make_valid("((("));
    CHECK_INT(4, min_add_to_make_valid("()))(("));
    CHECK_INT(0, min_add_to_make_valid("(())"));
}
