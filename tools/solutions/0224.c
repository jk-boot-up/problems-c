//// h
/* Evaluates an expression of numbers, + , - , brackets and spaces. */
int calculate(const char *s);
//// v1
/* Adds up to the closing bracket or the end, and moves *s past it. */
static int sum(const char **s) {
    int total = 0, sign = 1;
    while (**s) {
        char c = *(*s)++;
        if (c == ')') break;
        if (c == '+') sign = 1;
        if (c == '-') sign = -1;
        if (c == '(') total += sign * sum(s);
        if (isdigit((unsigned char)c)) {
            int number = c - '0';
            while (isdigit((unsigned char)**s)) number = 10 * number + (*(*s)++ - '0');
            total += sign * number;
        }
    }
    return total;
}

int calculate(const char *s) {
    return sum(&s);
}
//// v2
int calculate(const char *s) {
    Vec stack = {0};
    int result = 0, number = 0, sign = 1;
    for (; *s; s++) {
        if (isdigit((unsigned char)*s)) {
            number = number * 10 + (*s - '0');
        } else if (*s == '+' || *s == '-') {
            result += sign * number;
            number = 0;
            sign = *s == '+' ? 1 : -1;
        } else if (*s == '(') {
            vec_push(&stack, result);
            vec_push(&stack, sign);
            result = 0;
            sign = 1;
        } else if (*s == ')') {
            result += sign * number;
            number = 0;
            result *= vec_pop(&stack);
            result += vec_pop(&stack);
        }
    }
    vec_free(&stack);
    return result + sign * number;
}
//// test
TEST(evaluates) {
    CHECK_INT(2, calculate("1 + 1"));
    CHECK_INT(3, calculate(" 2-1 + 2 "));
    CHECK_INT(23, calculate("(1+(4+5+2)-3)+(6+8)"));
    CHECK_INT(-5, calculate("-(2 + 3)"));
    CHECK_INT(3, calculate("1-(  -2)"));
    CHECK_INT(2147483647, calculate("2147483647"));
}
