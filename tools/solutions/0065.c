//// h
/* Returns whether s is a number: an optional sign, digits with an optional point, and an optional exponent such as e-7. */
bool is_number(const char *s);
//// v1
bool is_number(const char *s) {
    bool digits = false, dot = false, exponent = false;
    for (int i = 0; s[i]; i++) {
        char c = s[i];
        if (c >= '0' && c <= '9') {
            digits = true;
        } else if (c == '+' || c == '-') {
            if (i > 0 && s[i - 1] != 'e' && s[i - 1] != 'E') return false;
        } else if (c == '.') {
            if (dot || exponent) return false;
            dot = true;
        } else if (c == 'e' || c == 'E') {
            if (exponent || !digits) return false;
            exponent = true;
            digits = false; /* the exponent needs its own digits */
        } else {
            return false;
        }
    }
    return digits;
}
//// v2
/* NEXT[state][kind], or -1; the kinds are sign, digit, point, e. */
static const int NEXT[8][4] = {
    {1, 2, 3, -1},   /* 0: start */
    {-1, 2, 3, -1},  /* 1: after the sign */
    {-1, 2, 4, 5},   /* 2: digits (may end) */
    {-1, 4, -1, -1}, /* 3: point without digits in front */
    {-1, 4, -1, 5},  /* 4: point after digits, or digits after it (may end) */
    {6, 7, -1, -1},  /* 5: after e */
    {-1, 7, -1, -1}, /* 6: after the sign of the exponent */
    {-1, 7, -1, -1}, /* 7: digits of the exponent (may end) */
};

bool is_number(const char *s) {
    int state = 0;
    for (; *s; s++) {
        int kind;
        if (*s == '+' || *s == '-') kind = 0;
        else if (*s >= '0' && *s <= '9') kind = 1;
        else if (*s == '.') kind = 2;
        else if (*s == 'e' || *s == 'E') kind = 3;
        else return false;
        state = NEXT[state][kind];
        if (state < 0) return false;
    }
    return state == 2 || state == 4 || state == 7;
}
//// test
TEST(valid) {
    const char *numbers[] = {"2", "0089", "-0.1", "+3.14", "4.", "-.9", "2e10", "-90E3", "3e+7", "53.5e93"};
    for (int i = 0; i < 10; i++) CHECK(is_number(numbers[i]));
}

TEST(invalid) {
    const char *texts[] = {"abc", "1a", "1e", "e3", "99e2.5", "--6", "-+3", "95a54e53", "."};
    for (int i = 0; i < 9; i++) CHECK(!is_number(texts[i]));
}
