//// h
/* Returns the fewest candies: at least one each, and more than a neighbour with a lower rating. */
int candy(const int *ratings, int n);
//// v1
int candy(const int *ratings, int n) {
    int *candies = xmalloc((size_t)n * sizeof *candies);
    for (int i = 0; i < n; i++) candies[i] = 1;
    bool changed = true;
    while (changed) {
        changed = false;
        for (int i = 0; i < n; i++) {
            int need = 1;
            if (i > 0 && ratings[i] > ratings[i - 1]) need = candies[i - 1] + 1;
            if (i + 1 < n && ratings[i] > ratings[i + 1]) need = imax(need, candies[i + 1] + 1);
            if (candies[i] < need) {
                candies[i] = need;
                changed = true;
            }
        }
    }
    int sum = 0;
    for (int i = 0; i < n; i++) sum += candies[i];
    free(candies);
    return sum;
}
//// v2
int candy(const int *ratings, int n) {
    int *candies = xmalloc((size_t)n * sizeof *candies);
    for (int i = 0; i < n; i++) {
        candies[i] = i > 0 && ratings[i] > ratings[i - 1] ? candies[i - 1] + 1 : 1;
    }
    int sum = candies[n - 1];
    for (int i = n - 2; i >= 0; i--) {
        if (ratings[i] > ratings[i + 1]) {
            candies[i] = imax(candies[i], candies[i + 1] + 1);
        }
        sum += candies[i];
    }
    free(candies);
    return sum;
}
//// test
TEST(valley) {
    CHECK_INT(5, candy(INTS(1, 0, 2)));
}

TEST(equal_neighbours) {
    CHECK_INT(4, candy(INTS(1, 2, 2)));
}

TEST(decreasing) {
    CHECK_INT(6, candy(INTS(3, 2, 1)));
}

TEST(single) {
    CHECK_INT(1, candy(INTS(7)));
}
