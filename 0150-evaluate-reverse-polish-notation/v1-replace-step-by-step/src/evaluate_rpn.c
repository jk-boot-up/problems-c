#include "evaluate_rpn.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

typedef struct {
    char op; /* 0 for a number */
    int number;
} Token;

int eval_rpn(char *const *tokens, int n) {
    Token *list = xmalloc((size_t)n * sizeof *list);
    for (int i = 0; i < n; i++) {
        bool is_op = strchr("+-*/", tokens[i][0]) && tokens[i][1] == '\0';
        list[i] = (Token){is_op ? tokens[i][0] : 0, is_op ? 0 : atoi(tokens[i])};
    }
    int i = 0;
    while (n > 1) {
        while (!list[i].op) i++;
        int a = list[i - 2].number, b = list[i - 1].number, value;
        switch (list[i].op) {
            case '+': value = a + b; break;
            case '-': value = a - b; break;
            case '*': value = a * b; break;
            default: value = a / b;
        }
        list[i - 2] = (Token){0, value}; /* three tokens become one */
        memmove(list + i - 1, list + i + 1, (size_t)(n - i - 1) * sizeof *list);
        n -= 2;
        i--;
    }
    int result = list[0].number;
    free(list);
    return result;
}
