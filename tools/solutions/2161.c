//// h
/*
 * Writes first the numbers below the pivot, then those equal to it, then the larger ones to out, each group in its old
 * order.
 */
void pivot_array(const int *nums, int n, int pivot, int *out);
//// v1
void pivot_array(const int *nums, int n, int pivot, int *out) {
    for (int group = -1; group <= 1; group++) {
        for (int i = 0; i < n; i++) {
            if (cmp_int(&nums[i], &pivot) == group) *out++ = nums[i];
        }
    }
}
//// v2
void pivot_array(const int *nums, int n, int pivot, int *out) {
    int front = 0, back = n - 1;
    for (int i = 0, j = n - 1; i < n; i++, j--) {
        if (nums[i] < pivot) out[front++] = nums[i];
        if (nums[j] > pivot) out[back--] = nums[j];
    }
    while (front <= back) out[front++] = pivot;
}
//// test
TEST(examples) {
    int out[7];
    pivot_array(INTS(9, 12, 5, 10, 14, 3, 10), 10, out);
    CHECK_ARR(out, 7, 9, 5, 3, 10, 10, 12, 14);
    pivot_array(INTS(-3, 4, 3, 2), 2, out);
    CHECK_ARR(out, 4, -3, 2, 4, 3);
    pivot_array(INTS(7), 7, out);
    CHECK_ARR(out, 1, 7);
}
