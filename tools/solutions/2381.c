//// h
/*
 * Each of the count shifts {start, end, direction} moves the letters from start to end by one step, forward for 1 and
 * backward for 0; 'a' follows 'z'. Returns the final string, which the caller frees.
 */
char *shifting_letters(const char *s, int (*shifts)[3], int count);
//// v1
char *shifting_letters(const char *s, int (*shifts)[3], int count) {
    char *text = copy_str(s);
    for (int q = 0; q < count; q++) {
        for (int i = shifts[q][0]; i <= shifts[q][1]; i++) {
            if (shifts[q][2] == 1) text[i] = text[i] == 'z' ? 'a' : (char)(text[i] + 1);
            else text[i] = text[i] == 'a' ? 'z' : (char)(text[i] - 1);
        }
    }
    return text;
}
//// v2
char *shifting_letters(const char *s, int (*shifts)[3], int count) {
    char *text = copy_str(s);
    int *change = xcalloc(strlen(s) + 1, sizeof *change), shift = 0;
    for (int q = 0; q < count; q++) {
        int by = shifts[q][2] == 1 ? 1 : -1;
        change[shifts[q][0]] += by;
        change[shifts[q][1] + 1] -= by;
    }
    for (int i = 0; text[i]; i++) {
        shift += change[i];
        text[i] = (char)('a' + ((text[i] - 'a' + shift) % 26 + 26) % 26); /* % can be negative */
    }
    free(change);
    return text;
}
//// sub
the character array. => the changed copy of the string.
//// test
TEST(examples) {
    CHECK_STR_FREE("ace", shifting_letters("abc", ROWS(3, {0, 1, 0}, {1, 2, 1}, {0, 2, 1})));
    CHECK_STR_FREE("catz", shifting_letters("dztz", ROWS(3, {0, 0, 0}, {1, 1, 1})));
    CHECK_STR_FREE("za", shifting_letters("az", ROWS(3, {0, 0, 0}, {1, 1, 1})));
}
