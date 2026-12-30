//// h
/*
 * The expression consists of numbers and the operators +, - and *. Returns the results of all ways to set parentheses, in
 * any order. The caller frees them.
 */
Vec diff_ways_to_compute(const char *expression);
//// v1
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
//// v2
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
//// test
static Vec sorted(const char *expression) {
    Vec results = diff_ways_to_compute(expression);
    sort_ints(results.data, results.len);
    return results;
}

TEST(examples) {
    CHECK_VEC("[0,2]", sorted("2-1-1"));
    CHECK_VEC("[-34,-14,-10,-10,10]", sorted("2*3-4*5"));
    CHECK_VEC("[11]", sorted("11"));
}
