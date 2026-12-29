//// h
/* Returns the second largest different digit in s, or -1. */
int second_highest(const char *s);
//// v1
int second_highest(const char *s) {
    bool seen[10] = {false};
    for (; *s; s++) {
        if (isdigit((unsigned char)*s)) seen[*s - '0'] = true;
    }
    int d = 9, found = 0;
    while (d >= 0 && (found += seen[d]) < 2) d--;
    return d;
}
//// v2
int second_highest(const char *s) {
    int first = -1, second = -1;
    for (; *s; s++) {
        if (!isdigit((unsigned char)*s)) continue;
        int d = *s - '0';
        if (d > first) {
            second = first;
            first = d;
        } else if (d < first && d > second) {
            second = d;
        }
    }
    return second;
}
//// test
TEST(examples) {
    CHECK_INT(2, second_highest("dfa12321afd"));
    CHECK_INT(-1, second_highest("abc1111"));
    CHECK_INT(-1, second_highest("xyz"));
    CHECK_INT(8, second_highest("8a9"));
    CHECK_INT(0, second_highest("ck077"));
}
