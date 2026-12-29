//// h
/* Returns the largest distance between two houses with different colors; there are at least two colors. */
int max_distance(const int *colors, int n);
//// v1
int max_distance(const int *colors, int n) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (colors[i] != colors[j]) best = imax(best, j - i);
        }
    }
    return best;
}
//// v2
int max_distance(const int *colors, int n) {
    int last = n - 1, best = 0;
    for (int i = 0; i < n; i++) {
        if (colors[i] != colors[0]) best = imax(best, i);
        if (colors[i] != colors[last]) best = imax(best, last - i);
    }
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(3, max_distance(INTS(1, 1, 1, 6, 1, 1, 1)));
    CHECK_INT(4, max_distance(INTS(1, 8, 3, 8, 3)));
    CHECK_INT(1, max_distance(INTS(0, 1)));
    CHECK_INT(4, max_distance(INTS(2, 3, 2, 2, 5, 2)));
}
