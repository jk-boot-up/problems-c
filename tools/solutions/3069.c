//// h
/*
 * The first number goes to one list, the second to another, and each further one to the first list if its last number is
 * larger, otherwise to the second. Writes the first list followed by the second to out, which has room for n >= 2 numbers.
 */
void result_array(const int *nums, int n, int *out);
//// v1
void result_array(const int *nums, int n, int *out) {
    int left = 0, right = n - 1;
    out[left] = nums[0];
    out[right] = nums[1];
    for (int i = 2; i < n; i++) {
        if (out[left] > out[right]) out[++left] = nums[i];
        else out[--right] = nums[i];
    }
    for (int i = right, j = n - 1; i < j; i++, j--) swap_int(&out[i], &out[j]);
}
//// v2
void result_array(const int *nums, int n, int *out) {
    Vec a = {0}, b = {0};
    vec_push(&a, nums[0]);
    vec_push(&b, nums[1]);
    for (int i = 2; i < n; i++) vec_push(vec_top(&a) > vec_top(&b) ? &a : &b, nums[i]);
    memcpy(out, a.data, (size_t)a.len * sizeof *out);
    memcpy(out + a.len, b.data, (size_t)b.len * sizeof *out);
    vec_free(&a);
    vec_free(&b);
}
//// test
TEST(examples) {
    int out[4];
    result_array(INTS(2, 1, 3), out);
    CHECK_ARR(out, 3, 2, 3, 1);
    result_array(INTS(5, 4, 3, 8), out);
    CHECK_ARR(out, 4, 5, 3, 4, 8);
    result_array(INTS(1, 2, 3, 4), out);
    CHECK_ARR(out, 4, 1, 2, 3, 4);
}
