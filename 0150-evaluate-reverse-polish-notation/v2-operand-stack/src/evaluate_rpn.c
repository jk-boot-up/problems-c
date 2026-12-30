#include "evaluate_rpn.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"

int eval_rpn(char *const *tokens, int n) {
    int *stack = xmalloc((size_t)n * sizeof *stack), top = 0;
    for (int i = 0; i < n; i++) {
        const char *t = tokens[i];
        if (t[1] != '\0' || !strchr("+-*/", t[0])) { /* a number */
            stack[top++] = atoi(t);
            continue;
        }
        int b = stack[--top], a = stack[--top];
        switch (t[0]) {
            case '+': stack[top++] = a + b; break;
            case '-': stack[top++] = a - b; break;
            case '*': stack[top++] = a * b; break;
            default: stack[top++] = a / b;
        }
    }
    int result = stack[0];
    free(stack);
    return result;
}
