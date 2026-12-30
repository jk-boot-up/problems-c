//// h
/* Returns the largest number of parentheses in s that are open at the same time. All parentheses are matched. */
int max_depth(const char *s);
//// v1
int max_depth(const char *s) {
    char *text = xmalloc(strlen(s) + 1);
    int size = 0, rounds = 0;
    for (; *s; s++) {
        if (*s == '(' || *s == ')') text[size++] = *s;
    }
    for (; size > 0; rounds++) {
        int kept = 0;
        for (int i = 0; i < size; i++) {
            if (i + 1 < size && text[i] == '(' && text[i + 1] == ')') i++;
            else text[kept++] = text[i];
        }
        size = kept;
    }
    free(text);
    return rounds;
}
//// v2
int max_depth(const char *s) {
    int depth = 0, best = 0;
    for (; *s; s++) {
        if (*s == '(') best = imax(best, ++depth);
        else if (*s == ')') depth--;
    }
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(3, max_depth("(1+(2*3)+((8)/4))+1"));
    CHECK_INT(3, max_depth("(1)+((2))+(((3)))"));
    CHECK_INT(3, max_depth("()(())((()()))"));
    CHECK_INT(0, max_depth("1+2"));
}
