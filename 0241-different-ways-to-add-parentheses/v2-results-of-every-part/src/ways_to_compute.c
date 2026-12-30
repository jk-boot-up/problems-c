#include "ways_to_compute.h"

#include <ctype.h>
#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

static int apply(char op, int a, int b) { return op == '+' ? a + b : op == '-' ? a - b : a * b; }

Vec diff_ways_to_compute(const char *expression) {
    Vec numbers = {0};
    StrBuf operators = {0};
    for (const char *c = expression; *c;) {
        if (isdigit((unsigned char)*c)) vec_push(&numbers, (int)strtol(c, (char **)&c, 10));
        else sb_char(&operators, *c++);
    }
    int n = numbers.len;
    Vec (*ways)[n] = xcalloc((size_t)n, sizeof *ways); /* ways[i][j]: results of the numbers i to j */
    for (int i = 0; i < n; i++) vec_push(&ways[i][i], numbers.data[i]);
    for (int width = 1; width < n; width++) {
        for (int i = 0; i + width < n; i++) {
            for (int k = i; k < i + width; k++) {
                const Vec *left = &ways[i][k], *right = &ways[k + 1][i + width];
                for (int a = 0; a < left->len; a++) {
                    for (int b = 0; b < right->len; b++) {
                        vec_push(&ways[i][i + width], apply(operators.data[k], left->data[a], right->data[b]));
                    }
                }
            }
        }
    }
    Vec result = ways[0][n - 1];
    for (int i = 0; i < n * n; i++) {
        if (i != n - 1) vec_free(&ways[i / n][i % n]);
    }
    free(ways);
    vec_free(&numbers);
    free(operators.data);
    return result;
}
