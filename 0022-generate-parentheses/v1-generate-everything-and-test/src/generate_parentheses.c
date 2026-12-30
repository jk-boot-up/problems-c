#include "generate_parentheses.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

static bool balanced(const char *text, int length) {
    int open = 0;
    for (int i = 0; i < length; i++) {
        open += text[i] == '(' ? 1 : -1;
        if (open < 0) return false;
    }
    return open == 0;
}

static void build(char *text, int length, int i, StrVec *out) {
    if (i == length) {
        if (balanced(text, length)) strvec_push(out, copy_mem(text, length));
        return;
    }
    text[i] = '(';
    build(text, length, i + 1, out);
    text[i] = ')';
    build(text, length, i + 1, out);
}

StrVec generate_parenthesis(int n) {
    StrVec out = {0};
    char *text = xmalloc((size_t)(2 * n));
    build(text, 2 * n, 0, &out);
    free(text);
    return out;
}
