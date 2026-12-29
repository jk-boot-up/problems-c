#include "basic_calculator.h"

#include <ctype.h>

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
