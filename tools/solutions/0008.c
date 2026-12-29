//// h
/* Reads spaces, a sign and digits at the start of s and returns the number, limited to the range of int. */
int my_atoi(const char *s);
//// v1
int my_atoi(const char *s) {
    int sign = 1, result = 0;
    while (*s == ' ') s++;
    if (*s == '+' || *s == '-') sign = *s++ == '-' ? -1 : 1;
    for (; *s >= '0' && *s <= '9'; s++) {
        int d = *s - '0';
        if (result > (INT_MAX - d) / 10) return sign == 1 ? INT_MAX : INT_MIN;
        result = result * 10 + d;
    }
    return sign * result;
}
//// v2
typedef enum { START, SIGN, NUMBER, END } State;

/* The next state after a space, a sign, a digit or any other character. */
static const State NEXT[3][4] = {
    {START, SIGN, NUMBER, END},
    {END, END, NUMBER, END},
    {END, END, NUMBER, END}};

int my_atoi(const char *s) {
    State state = START;
    int sign = 1;
    long long value = 0;
    for (; *s; s++) {
        int kind = *s == ' ' ? 0 : *s == '+' || *s == '-' ? 1 : *s >= '0' && *s <= '9' ? 2 : 3;
        state = NEXT[state][kind];
        if (state == END) break;
        if (state == SIGN && *s == '-') sign = -1;
        if (state == NUMBER) value = lmin(10 * value + *s - '0', sign > 0 ? INT_MAX : 1LL + INT_MAX);
    }
    return (int)(sign * value);
}
//// test
TEST(converts) {
    CHECK_INT(42, my_atoi("42"));
    CHECK_INT(-42, my_atoi("   -042"));
    CHECK_INT(1337, my_atoi("1337c0d3"));
    CHECK_INT(0, my_atoi("0-1"));
    CHECK_INT(0, my_atoi("words and 987"));
    CHECK_INT(INT_MIN, my_atoi("-91283472332"));
    CHECK_INT(INT_MAX, my_atoi("2147483648"));
    CHECK_INT(0, my_atoi(""));
}
