//// h
/* Removing "ab" from s gives x points, removing "ba" gives y points. Returns the largest possible number of points. */
int maximum_gain(const char *s, int x, int y);
//// v1
/* Removes the pair from the text as often as possible and returns how often. */
static int remove_pairs(char *text, const char *pair) {
    int size = 0, count = 0; /* text[0] to text[size - 1] is the stack */
    for (const char *c = text; *c; c++) {
        if (size > 0 && text[size - 1] == pair[0] && *c == pair[1]) {
            size--;
            count++;
        } else {
            text[size++] = *c;
        }
    }
    text[size] = '\0';
    return count;
}

int maximum_gain(const char *s, int x, int y) {
    char *text = copy_str(s);
    int gain = remove_pairs(text, x >= y ? "ab" : "ba") * imax(x, y);
    gain += remove_pairs(text, x >= y ? "ba" : "ab") * imin(x, y);
    free(text);
    return gain;
}
//// v2
int maximum_gain(const char *s, int x, int y) {
    char first = x >= y ? 'a' : 'b', second = x >= y ? 'b' : 'a'; /* the pair with more points */
    int high = imax(x, y), low = imin(x, y), open = 0, rest = 0, gain = 0;
    for (; *s; s++) {
        if (*s == first) {
            open++;
        } else if (*s != second) {
            gain += low * imin(open, rest);
            open = rest = 0;
        } else if (open > 0) {
            open--;
            gain += high;
        } else {
            rest++;
        }
    }
    return gain + low * imin(open, rest);
}
//// test
TEST(examples) {
    CHECK_INT(19, maximum_gain("cdbcbbaaabab", 4, 5));
    CHECK_INT(20, maximum_gain("aabbaaxybbaabb", 5, 4));
    CHECK_INT(0, maximum_gain("aaa", 1, 1));
    CHECK_INT(7, maximum_gain("ab", 7, 9));
}
