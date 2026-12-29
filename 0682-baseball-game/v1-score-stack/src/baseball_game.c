#include "baseball_game.h"

#include <stdlib.h>
#include <string.h>

#include "vec.h"

int cal_points(char *const *operations, int n) {
    Vec stack = {0};
    for (int i = 0; i < n; i++) {
        const char *op = operations[i];
        if (strcmp(op, "+") == 0) {
            int top = vec_pop(&stack), second = vec_top(&stack);
            vec_push(&stack, top);
            vec_push(&stack, top + second);
        } else if (strcmp(op, "D") == 0) {
            vec_push(&stack, 2 * vec_top(&stack));
        } else if (strcmp(op, "C") == 0) {
            vec_pop(&stack);
        } else {
            vec_push(&stack, atoi(op));
        }
    }
    int sum = 0;
    while (stack.len > 0) sum += vec_pop(&stack);
    vec_free(&stack);
    return sum;
}
