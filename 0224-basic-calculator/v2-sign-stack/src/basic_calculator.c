#include "basic_calculator.h"

#include <ctype.h>

#include "vec.h"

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
