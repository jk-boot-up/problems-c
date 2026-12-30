//// h
/* Writes the numbers 1 to n to out, sorted like texts: 1, 10, 11, 2, ... */
void lexical_order(int n, int *out);
//// v1
typedef char Text[12];

static int by_text(const void *a, const void *b) { return strcmp(a, b); }

void lexical_order(int n, int *out) {
    Text *texts = xmalloc((size_t)n * sizeof *texts);
    for (int i = 0; i < n; i++) snprintf(texts[i], sizeof texts[i], "%d", i + 1);
    qsort(texts, (size_t)n, sizeof *texts, by_text);
    for (int i = 0; i < n; i++) out[i] = atoi(texts[i]);
    free(texts);
}
//// v2
/* Writes x and all numbers that start with its digits, and returns the place behind them. */
static int *visit(int x, int n, int *out) {
    if (x > n) return out;
    *out++ = x;
    for (int digit = 0; digit <= 9; digit++) out = visit(10 * x + digit, n, out);
    return out;
}

void lexical_order(int n, int *out) {
    for (int first = 1; first <= 9; first++) out = visit(first, n, out);
}
//// v3
void lexical_order(int n, int *out) {
    int cur = 1;
    for (int i = 0; i < n; i++) {
        out[i] = cur;
        if (cur * 10 <= n) {
            cur *= 10;
        } else {
            while (cur % 10 == 9 || cur + 1 > n) cur /= 10;
            cur++;
        }
    }
}
//// test
TEST(examples) {
    int out[13];
    lexical_order(13, out);
    CHECK_ARR(out, 13, 1, 10, 11, 12, 13, 2, 3, 4, 5, 6, 7, 8, 9);
    lexical_order(2, out);
    CHECK_ARR(out, 2, 1, 2);
    lexical_order(1, out);
    CHECK_ARR(out, 1, 1);
}

TEST(sorted_like_texts) {
    int sizes[] = {9, 10, 99, 100, 101, 1234, 50000};
    static int out[50000];
    for (int s = 0; s < 7; s++) {
        char before[12] = "", text[12];
        lexical_order(sizes[s], out);
        for (int i = 0; i < sizes[s]; i++) { /* strictly ascending, so no number occurs twice */
            snprintf(text, sizeof text, "%d", out[i]);
            CHECK(out[i] >= 1 && out[i] <= sizes[s] && strcmp(before, text) < 0);
            strcpy(before, text);
        }
    }
}
