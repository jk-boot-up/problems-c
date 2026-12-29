//// h
/* In each second, every "01" in s becomes "10" at the same time. Returns after how many seconds there is none left. */
int seconds_to_remove_occurrences(const char *s);
//// v1
int seconds_to_remove_occurrences(const char *s) {
    char *text = copy_str(s);
    int time = 0;
    for (; strstr(text, "01"); time++) {
        for (char *p = text; (p = strstr(p, "01")); p += 2) {
            p[0] = '1';
            p[1] = '0';
        }
    }
    free(text);
    return time;
}
//// v2
int seconds_to_remove_occurrences(const char *s) {
    int zeros = 0, time = 0;
    for (; *s; s++) {
        if (*s == '0') zeros++;
        else if (zeros > 0) time = imax(time + 1, zeros);
    }
    return time;
}
//// sub
Let replace do the simultaneous step until nothing changes. => Let one pass over the text do the simultaneous step until nothing changes.
`replace` goes from left to right and never uses a replaced character again, => The search with `strstr` goes from left to right and continues behind a replaced pair,
//// test
TEST(examples) {
    CHECK_INT(4, seconds_to_remove_occurrences("0110101"));
    CHECK_INT(0, seconds_to_remove_occurrences("11100"));
    CHECK_INT(3, seconds_to_remove_occurrences("0001"));
    CHECK_INT(3, seconds_to_remove_occurrences("0111"));
}
