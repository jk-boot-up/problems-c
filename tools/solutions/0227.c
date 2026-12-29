//// h
/* Returns the value of an expression of numbers >= 0, + - * / and spaces. Divisions round towards 0. */
int calculate(const char *s);
//// v1
int calculate(const char *s) {
    Vec stack = {0}; /* the terms of the sum */
    int num = 0;
    char op = '+';
    for (int i = 0; s[i]; i++) {
        bool digit = isdigit((unsigned char)s[i]);
        if (digit) num = num * 10 + (s[i] - '0');
        if ((digit || s[i] == ' ') && s[i + 1]) continue;
        if (op == '+') vec_push(&stack, num);
        else if (op == '-') vec_push(&stack, -num);
        else if (op == '*') vec_push(&stack, vec_pop(&stack) * num);
        else vec_push(&stack, vec_pop(&stack) / num);
        op = s[i];
        num = 0;
    }
    int sum = 0;
    while (stack.len > 0) sum += vec_pop(&stack);
    vec_free(&stack);
    return sum;
}
//// v2
int calculate(const char *s) {
    long long result = 0, last = 0, num = 0;
    char op = '+';
    for (int i = 0, n = (int)strlen(s); i <= n; i++) {
        char c = i < n ? s[i] : '+'; /* the end closes the last term */
        if (c == ' ') continue;
        if (isdigit((unsigned char)c)) {
            num = num * 10 + (c - '0');
            continue;
        }
        if (op == '*') {
            last *= num;
        } else if (op == '/') {
            last /= num;
        } else {
            result += last;
            last = op == '+' ? num : -num;
        }
        op = c;
        num = 0;
    }
    return (int)(result + last);
}
//// test
TEST(evaluates) {
    CHECK_INT(7, calculate("3+2*2"));
    CHECK_INT(1, calculate(" 3/2 "));
    CHECK_INT(5, calculate(" 3+5 / 2 "));
    CHECK_INT(13, calculate("14-3/2"));
    CHECK_INT(1, calculate("1-1+1"));
    CHECK_INT(0, calculate("0"));
    CHECK_INT(21, calculate("2*3*4-10/3"));
    CHECK_INT(-1, calculate("1-5/2"));
    CHECK_INT(42, calculate("42"));
}
