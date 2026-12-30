#include "generate_parentheses.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

static void backtrack(int n, int open, int close, char *text, StrVec *out) {
    int length = open + close;
    if (length == 2 * n) {
        strvec_push(out, copy_mem(text, length));
        return;
    }
    if (open < n) {
        text[length] = '(';
        backtrack(n, open + 1, close, text, out);
    }
    if (close < open) {
        text[length] = ')';
        backtrack(n, open, close + 1, text, out);
    }
}

StrVec generate_parenthesis(int n) {
    StrVec out = {0};
    char *text = xmalloc((size_t)(2 * n));
    backtrack(n, 0, 0, text, &out);
    free(text);
    return out;
}
