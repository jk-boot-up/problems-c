//// h
/*
 * n elements have no color (0) at first. Each of the count queries {index, color} paints one of them. Writes to out[q] how
 * many neighbours have the same color after query q.
 */
void color_the_array(int n, int (*queries)[2], int count, int *out);
//// v1
void color_the_array(int n, int (*queries)[2], int count, int *out) {
    int *color = xcalloc((size_t)n, sizeof *color);
    for (int q = 0; q < count; q++) {
        color[queries[q][0]] = queries[q][1];
        out[q] = 0;
        for (int i = 1; i < n; i++) out[q] += color[i] != 0 && color[i] == color[i - 1];
    }
    free(color);
}
//// v2
/* Returns how many of the two neighbours have the color of element i. */
static int matches(const int *color, int i) {
    return color[i] == 0 ? 0 : (color[i - 1] == color[i]) + (color[i + 1] == color[i]);
}

void color_the_array(int n, int (*queries)[2], int count, int *out) {
    int *color = xcalloc((size_t)n + 2, sizeof *color), same = 0; /* a 0 on both sides */
    for (int q = 0; q < count; q++) {
        int i = queries[q][0] + 1;
        same -= matches(color, i);
        color[i] = queries[q][1];
        same += matches(color, i);
        out[q] = same;
    }
    free(color);
}
//// test
TEST(examples) {
    int out[5];
    color_the_array(4, ROWS(2, {0, 2}, {1, 2}, {3, 1}, {1, 1}, {2, 1}), out);
    CHECK_ARR(out, 5, 0, 1, 1, 0, 2);
    color_the_array(1, ROWS(2, {0, 100000}), out);
    CHECK_ARR(out, 1, 0);
    color_the_array(2, ROWS(2, {0, 3}, {1, 3}, {1, 3}), out);
    CHECK_ARR(out, 3, 0, 1, 1);
}
