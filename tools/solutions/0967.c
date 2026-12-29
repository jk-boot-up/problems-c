//// h
/*
 * Returns all numbers with n >= 2 digits and no leading 0 in which neighbouring digits differ by k. The caller frees the
 * result.
 */
Vec nums_same_consec_diff(int n, int k);
//// v1
Vec nums_same_consec_diff(int n, int k) {
    Vec level = {0};
    for (int digit = 1; digit <= 9; digit++) vec_push(&level, digit);
    for (int length = 2; length <= n; length++) {
        Vec next = {0};
        for (int i = 0; i < level.len; i++) {
            int number = level.data[i], last = number % 10;
            if (last >= k) vec_push(&next, 10 * number + last - k);
            if (k > 0 && last + k <= 9) vec_push(&next, 10 * number + last + k);
        }
        vec_free(&level);
        level = next;
    }
    return level;
}
//// v2
static void extend(int number, int left, int k, Vec *out) {
    if (left == 0) {
        vec_push(out, number);
        return;
    }
    int last = number % 10;
    if (last >= k) extend(10 * number + last - k, left - 1, k, out);
    if (k > 0 && last + k <= 9) extend(10 * number + last + k, left - 1, k, out);
}

Vec nums_same_consec_diff(int n, int k) {
    Vec out = {0};
    for (int first = 1; first <= 9; first++) extend(first, n - 1, k, &out);
    return out;
}
//// test
TEST(examples) {
    CHECK_VEC("[181,292,707,818,929]", nums_same_consec_diff(3, 7));
    CHECK_VEC("[10,12,21,23,32,34,43,45,54,56,65,67,76,78,87,89,98]", nums_same_consec_diff(2, 1));
    CHECK_VEC("[11,22,33,44,55,66,77,88,99]", nums_same_consec_diff(2, 0));
    CHECK_VEC("[90]", nums_same_consec_diff(2, 9));
}
