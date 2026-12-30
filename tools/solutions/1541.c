//// h
/* Each "(" must be closed by "))". Returns the fewest brackets to insert into s until this is the case everywhere. */
int min_insertions(const char *s);
//// v1
int min_insertions(const char *s) {
    char *open = xmalloc(strlen(s) + 1); /* the stack */
    int size = 0, inserted = 0;
    for (int i = 0; s[i]; i++) {
        if (s[i] == '(') {
            open[size++] = '(';
            continue;
        }
        if (s[i + 1] == ')') i++; else inserted++;
        if (size == 0) inserted++; else size--;
    }
    free(open);
    return inserted + 2 * size;
}
//// v2
int min_insertions(const char *s) {
    int inserted = 0, needed = 0; /* needed: closing brackets */
    for (; *s; s++) {
        if (*s == '(') {
            if (needed % 2 == 1) {
                inserted++;
                needed--;
            }
            needed += 2;
        } else if (--needed < 0) {
            inserted++;
            needed = 1;
        }
    }
    return inserted + needed;
}
//// test
TEST(examples) {
    CHECK_INT(1, min_insertions("(()))"));
    CHECK_INT(0, min_insertions("())"));
    CHECK_INT(3, min_insertions("))())("));
    CHECK_INT(5, min_insertions(")))))))"));
}
