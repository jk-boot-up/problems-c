//// h
/*
 * In each round, Alice and then Bob take the smallest number that is left; then Bob and after him Alice append theirs to
 * the result. Writes the result to out; n is even.
 */
void number_game(const int *nums, int n, int *out);
//// v1
static int remove_smallest(int *left, int n) {
    int best = 0;
    for (int i = 1; i < n; i++) {
        if (left[i] < left[best]) best = i;
    }
    int value = left[best];
    left[best] = INT_MAX;
    return value;
}

void number_game(const int *nums, int n, int *out) {
    int *left = copy_ints(nums, n);
    for (int i = 0; i < n; i += 2) {
        out[i + 1] = remove_smallest(left, n);
        out[i] = remove_smallest(left, n);
    }
    free(left);
}
//// v2
void number_game(const int *nums, int n, int *out) {
    memcpy(out, nums, (size_t)n * sizeof *out);
    sort_ints(out, n);
    for (int i = 0; i < n; i += 2) swap_int(&out[i], &out[i + 1]);
}
//// test
TEST(examples) {
    int out[4];
    number_game(INTS(5, 4, 2, 3), out);
    CHECK_ARR(out, 4, 3, 2, 5, 4);
    number_game(INTS(2, 5), out);
    CHECK_ARR(out, 2, 5, 2);
    number_game(INTS(2, 1, 2, 1), out);
    CHECK_ARR(out, 4, 1, 1, 2, 2);
}
