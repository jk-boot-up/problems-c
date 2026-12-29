#include "expression_add_operators.h"

#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>

#include "util.h"
#include "vec.h"

/* Returns whether the expression has this value and no number with a zero in front. */
static bool hits(const char *text, int target) {
    long long sum = 0, product = 1;
    char before = '+';
    for (const char *c = text; *c;) {
        const char *start = c;
        long long number = 0;
        while (isdigit((unsigned char)*c)) number = 10 * number + *c++ - '0';
        if (c - start > 1 && *start == '0') return false;
        if (before == '*') {
            product *= number;
        } else {
            if (start > text) sum += product;
            product = before == '+' ? number : -number;
        }
        if (*c) before = *c++;
    }
    return sum + product == target;
}

static void build(const char *num, int i, StrBuf *text, int target, StrVec *out) {
    if (!num[i]) {
        text->data[text->len] = '\0';
        if (hits(text->data, target)) strvec_push(out, copy_str(text->data));
        return;
    }
    int length = text->len;
    for (const char *op = "_+-*"; *op; op++) { /* _ stands for no operator */
        if (*op != '_') sb_char(text, *op);
        sb_char(text, num[i]);
        build(num, i + 1, text, target, out);
        text->len = length;
    }
}

StrVec add_operators(const char *num, int target) {
    StrVec out = {0};
    StrBuf text = {0};
    sb_char(&text, num[0]);
    build(num, 1, &text, target, &out);
    free(text.data);
    return out;
}
