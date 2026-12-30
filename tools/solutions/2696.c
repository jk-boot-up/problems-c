//// h
/* The substrings "AB" and "CD" can be removed, also new ones. Returns the smallest possible length of the string. */
int min_length(const char *s);
//// v1
int min_length(const char *s) {
    char *text = copy_str(s), *pair;
    while ((pair = strstr(text, "AB")) || (pair = strstr(text, "CD"))) memmove(pair, pair + 2, strlen(pair + 2) + 1);
    int length = (int)strlen(text);
    free(text);
    return length;
}
//// v2
int min_length(const char *s) {
    char *stack = xmalloc(strlen(s) + 1);
    int size = 0;
    for (; *s; s++) {
        char top = size == 0 ? '\0' : stack[size - 1];
        if ((*s == 'B' && top == 'A') || (*s == 'D' && top == 'C')) size--;
        else stack[size++] = *s;
    }
    free(stack);
    return size;
}
//// sub
Remove all visible pairs until the string does not change. => Remove pairs until there is none left.
Each round of `replace` can create new pairs, so repeat it. => Each removal can create a new pair, so search again from the beginning.
**O(n)** — the new strings. => **O(n)** — the changed copy of the string.
//// test
TEST(examples) {
    CHECK_INT(2, min_length("ABFCACDB"));
    CHECK_INT(5, min_length("ACBBD"));
    CHECK_INT(0, min_length("ACDB"));
}
