//// h
/*
 * All heights are different. Person i sees a person further right if everybody between them is shorter than both. Writes the
 * number of people each person sees to out.
 */
void can_see_persons_count(const int *heights, int n, int *out);
//// v1
void can_see_persons_count(const int *heights, int n, int *out) {
    for (int i = 0; i < n; i++) {
        int tallest = 0;
        out[i] = 0;
        for (int j = i + 1; j < n && tallest < heights[i]; j++) {
            if (heights[j] <= tallest) continue;
            out[i]++;
            tallest = heights[j];
        }
    }
}
//// v2
void can_see_persons_count(const int *heights, int n, int *out) {
    Vec stack = {0};
    for (int i = n - 1; i >= 0; i--) {
        out[i] = 0;
        for (; stack.len > 0 && vec_top(&stack) < heights[i]; vec_pop(&stack)) out[i]++;
        out[i] += stack.len > 0;
        vec_push(&stack, heights[i]);
    }
    vec_free(&stack);
}
//// test
TEST(examples) {
    int out[6];
    can_see_persons_count(INTS(10, 6, 8, 5, 11, 9), out);
    CHECK_ARR(out, 6, 3, 1, 2, 1, 1, 0);
    can_see_persons_count(INTS(5, 1, 2, 3, 10), out);
    CHECK_ARR(out, 5, 4, 1, 1, 1, 0);
    can_see_persons_count(INTS(4), out);
    CHECK_ARR(out, 1, 0);
    can_see_persons_count(INTS(3, 2, 1), out);
    CHECK_ARR(out, 3, 1, 1, 0);
}
