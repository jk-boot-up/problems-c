#include "basic_calculator_ii.h"

#include <ctype.h>
#include <stdbool.h>

#include "vec.h"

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
