//// h
/* s has as many L as R. Returns into how many parts with this property it can be cut at most. */
int balanced_string_split(const char *s);
//// v1
int balanced_string_split(const char *s) {
    char *open = xmalloc(strlen(s) + 1); /* the stack */
    int size = 0, parts = 0;
    for (; *s; s++) {
        if (size == 0 || open[size - 1] == *s) open[size++] = *s;
        else size--;
        parts += size == 0;
    }
    free(open);
    return parts;
}
//// v2
int balanced_string_split(const char *s) {
    int balance = 0, parts = 0;
    for (; *s; s++) {
        balance += *s == 'L' ? 1 : -1;
        parts += balance == 0;
    }
    return parts;
}
//// test
TEST(examples) {
    CHECK_INT(4, balanced_string_split("RLRRLLRLRL"));
    CHECK_INT(2, balanced_string_split("RLRRRLLRLL"));
    CHECK_INT(1, balanced_string_split("LLLLRRRR"));
}
