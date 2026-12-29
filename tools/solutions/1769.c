//// h
/*
 * A '1' in boxes is a box with one ball; one operation moves a ball to a neighbouring box. Writes for each box the fewest
 * operations to bring all balls there to out.
 */
void min_operations(const char *boxes, int *out);
//// v1
void min_operations(const char *boxes, int *out) {
    for (int i = 0; boxes[i]; i++) {
        out[i] = 0;
        for (int j = 0; boxes[j]; j++) out[i] += boxes[j] == '1' ? abs(i - j) : 0;
    }
}
//// v2
void min_operations(const char *boxes, int *out) {
    int n = (int)strlen(boxes);
    for (int i = 0, balls = 0, cost = 0; i < n; i++) {
        out[i] = cost;
        balls += boxes[i] - '0';
        cost += balls;
    }
    for (int i = n - 1, balls = 0, cost = 0; i >= 0; i--) {
        out[i] += cost;
        balls += boxes[i] - '0';
        cost += balls;
    }
}
//// test
TEST(examples) {
    int out[6];
    min_operations("110", out);
    CHECK_ARR(out, 3, 1, 1, 3);
    min_operations("001011", out);
    CHECK_ARR(out, 6, 11, 8, 5, 4, 3, 4);
    min_operations("1", out);
    CHECK_ARR(out, 1, 0);
}
