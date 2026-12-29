//// h
/*
 * Half of the n numbers are positive, half are negative. Writes them to out in turn, starting with a positive one; the order
 * within each sign stays the same.
 */
void rearrange_array(const int *nums, int n, int *out);
//// v1
void rearrange_array(const int *nums, int n, int *out) {
    Vec positive = {0}, negative = {0};
    for (int i = 0; i < n; i++) vec_push(nums[i] > 0 ? &positive : &negative, nums[i]);
    for (int i = 0; i < positive.len; i++) {
        out[2 * i] = positive.data[i];
        out[2 * i + 1] = negative.data[i];
    }
    vec_free(&positive);
    vec_free(&negative);
}
//// v2
void rearrange_array(const int *nums, int n, int *out) {
    int positive = 0, negative = 1; /* where to write next */
    for (int i = 0; i < n; i++) {
        int *at = nums[i] > 0 ? &positive : &negative;
        out[*at] = nums[i];
        *at += 2;
    }
}
//// test
TEST(examples) {
    int out[6];
    rearrange_array(INTS(3, 1, -2, -5, 2, -4), out);
    CHECK_ARR(out, 6, 3, -2, 1, -5, 2, -4);
    rearrange_array(INTS(-1, 1), out);
    CHECK_ARR(out, 2, 1, -1);
    rearrange_array(INTS(-1, -2, 5, 6), out);
    CHECK_ARR(out, 4, 5, -1, 6, -2);
}
