#include "ways_to_compute.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "vec.h"

static int apply(char op, int a, int b) { return op == '+' ? a + b : op == '-' ? a - b : a * b; }

/* Returns the results of the text from begin up to, but not including, end. */
static Vec compute(const char *begin, const char *end) {
    Vec out = {0};
    for (const char *op = begin; op < end; op++) {
        if (isdigit((unsigned char)*op)) continue;
        Vec left = compute(begin, op), right = compute(op + 1, end);
        for (int i = 0; i < left.len; i++) {
            for (int j = 0; j < right.len; j++) vec_push(&out, apply(*op, left.data[i], right.data[j]));
        }
        vec_free(&left);
        vec_free(&right);
    }
    if (out.len == 0) vec_push(&out, atoi(begin));
    return out;
}

Vec diff_ways_to_compute(const char *expression) { return compute(expression, expression + strlen(expression)); }
