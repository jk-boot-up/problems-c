//// h
/* Removes k equal neighbouring letters (k >= 2) again and again until this is not possible. The caller frees the result. */
char *remove_duplicates(const char *s, int k);
//// v1
/* Returns the start of the first k equal letters, or -1. */
static int find_group(const char *text, int k) {
    int run = 0;
    for (int i = 0; text[i]; i++) {
        run = i > 0 && text[i] == text[i - 1] ? run + 1 : 1;
        if (run == k) return i - k + 1;
    }
    return -1;
}

char *remove_duplicates(const char *s, int k) {
    char *text = copy_str(s);
    int start;
    while ((start = find_group(text, k)) >= 0) {
        char *rest = text + start + k;
        memmove(text + start, rest, strlen(rest) + 1);
    }
    return text;
}
//// v2
typedef struct {
    char letter;
    int count;
} Run;

char *remove_duplicates(const char *s, int k) {
    Run *stack = xmalloc((strlen(s) + 1) * sizeof *stack);
    int size = 0;
    for (; *s; s++) {
        if (size == 0 || stack[size - 1].letter != *s) stack[size++] = (Run){*s, 1};
        else if (++stack[size - 1].count == k) size--;
    }
    StrBuf out = {0};
    for (int i = 0; i < size; i++) {
        for (int c = 0; c < stack[i].count; c++) sb_char(&out, stack[i].letter);
    }
    free(stack);
    return sb_take(&out);
}
//// test
TEST(removes) {
    CHECK_STR_FREE("abcd", remove_duplicates("abcd", 2));
    CHECK_STR_FREE("aa", remove_duplicates("deeedbbcccbdaa", 3));
    CHECK_STR_FREE("ps", remove_duplicates("pbbcggttciiippooaais", 2));
    CHECK_STR_FREE("", remove_duplicates("aaaa", 2));
    CHECK_STR_FREE("aa", remove_duplicates("aaaaa", 3));
}
