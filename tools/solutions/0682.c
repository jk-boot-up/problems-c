//// h
/*
 * Each operation is a new score, "+" (sum of the last two scores), "D" (twice the last score) or "C" (delete the last
 * score). Returns the sum of all scores at the end.
 */
int cal_points(char *const *operations, int n);
//// v1
int cal_points(char *const *operations, int n) {
    Vec stack = {0};
    for (int i = 0; i < n; i++) {
        const char *op = operations[i];
        if (strcmp(op, "+") == 0) {
            int top = vec_pop(&stack), second = vec_top(&stack);
            vec_push(&stack, top);
            vec_push(&stack, top + second);
        } else if (strcmp(op, "D") == 0) {
            vec_push(&stack, 2 * vec_top(&stack));
        } else if (strcmp(op, "C") == 0) {
            vec_pop(&stack);
        } else {
            vec_push(&stack, atoi(op));
        }
    }
    int sum = 0;
    while (stack.len > 0) sum += vec_pop(&stack);
    vec_free(&stack);
    return sum;
}
//// v2
int cal_points(char *const *operations, int n) {
    int *scores = xmalloc((size_t)n * sizeof *scores), size = 0, total = 0;
    for (int i = 0; i < n; i++) {
        const char *op = operations[i];
        if (*op == 'C') {
            total -= scores[--size];
            continue;
        }
        if (*op == 'D') scores[size] = 2 * scores[size - 1];
        else if (*op == '+') scores[size] = scores[size - 1] + scores[size - 2];
        else scores[size] = atoi(op);
        total += scores[size++];
    }
    free(scores);
    return total;
}
//// test
TEST(examples) {
    CHECK_INT(30, cal_points(STRS("5", "2", "C", "D", "+")));
    CHECK_INT(27, cal_points(STRS("5", "-2", "4", "C", "D", "9", "+", "+")));
    CHECK_INT(0, cal_points(STRS("1", "C")));
}
