//// h
/* Takes exactly k of the n cards, each from the beginning or the end of the row. Returns the largest sum of points. */
int max_score(const int *card_points, int n, int k);
//// v1
int max_score(const int *card_points, int n, int k) {
    if (k == 0) return 0;
    return imax(card_points[0] + max_score(card_points + 1, n - 1, k - 1),
                card_points[n - 1] + max_score(card_points, n - 1, k - 1));
}
//// v2
int max_score(const int *card_points, int n, int k) {
    int sum = 0;
    for (int i = 0; i < k; i++) sum += card_points[i];
    int best = sum;
    for (int back = 1; back <= k; back++) {
        sum += card_points[n - back] - card_points[k - back];
        best = imax(best, sum);
    }
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(12, max_score(INTS(1, 2, 3, 4, 5, 6, 1), 3));
    CHECK_INT(4, max_score(INTS(2, 2, 2), 2));
    CHECK_INT(55, max_score(INTS(9, 7, 7, 9, 7, 7, 9), 7));
    CHECK_INT(202, max_score(INTS(1, 79, 80, 1, 1, 1, 200, 1), 3));
}
