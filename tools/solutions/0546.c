//// h
/* Each step removes k neighbouring boxes of one color and gives k * k points. Returns the most points for all n boxes. */
int remove_boxes(const int *boxes, int n);
//// v1
int remove_boxes(const int *boxes, int n) {
    int *rest = xmalloc((size_t)n * sizeof *rest), best = 0;
    for (int i = 0, j; i < n; i = j) {
        for (j = i; j < n && boxes[j] == boxes[i];) j++;
        for (int k = 0; k < i; k++) rest[k] = boxes[k];
        for (int k = j; k < n; k++) rest[i + k - j] = boxes[k];
        best = imax(best, (j - i) * (j - i) + remove_boxes(rest, n - (j - i)));
    }
    free(rest);
    return best;
}
//// v2
/* Most points for the boxes l to r with k more boxes of the color of box l directly in front of them. */
static int solve(const int *boxes, int n, int (*memo)[n][n], int l, int r, int k) {
    if (l > r) return 0;
    int *known = &memo[l][r][k];
    if (*known > 0) return *known;
    while (l < r && boxes[l + 1] == boxes[l]) { /* equal neighbours always go together */
        l++;
        k++;
    }
    int points = (k + 1) * (k + 1) + solve(boxes, n, memo, l + 1, r, 0);
    for (int m = l + 1; m <= r; m++) {
        if (boxes[m] != boxes[l]) continue;
        points = imax(points, solve(boxes, n, memo, l + 1, m - 1, 0) + solve(boxes, n, memo, m, r, k + 1));
    }
    return *known = points;
}

int remove_boxes(const int *boxes, int n) {
    int (*memo)[n][n] = xcalloc((size_t)n, sizeof *memo);
    int result = solve(boxes, n, memo, 0, n - 1, 0);
    free(memo);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(23, remove_boxes(INTS(1, 3, 2, 2, 2, 3, 4, 3, 1)));
    CHECK_INT(9, remove_boxes(INTS(1, 1, 1)));
    CHECK_INT(1, remove_boxes(INTS(1)));
    CHECK_INT(5, remove_boxes(INTS(1, 2, 1)));
    CHECK_INT(11, remove_boxes(INTS(1, 2, 1, 3, 1)));
}
