#include "longest_valid_parentheses.h"

#include "util.h"
#include "vec.h"

int longest_valid_parentheses(const char *s) {
    Vec stack = {0}; /* open brackets, above the last index that no substring can cross */
    vec_push(&stack, -1);
    int best = 0;
    for (int i = 0; s[i]; i++) {
        if (s[i] == '(') {
            vec_push(&stack, i);
        } else {
            vec_pop(&stack);
            if (stack.len == 0) vec_push(&stack, i);
            else best = imax(best, i - vec_top(&stack));
        }
    }
    vec_free(&stack);
    return best;
}
