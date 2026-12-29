//// h
/*
 * Writes how many indices of nums1 hold a number that occurs in nums2, and the reverse, to out. All numbers are from 1 to
 * 100.
 */
void find_intersection_values(const int *nums1, int m, const int *nums2, int n, int out[2]);
//// v1
/* Returns how many of the numbers in a occur in b. */
static int found(const int *a, int m, const int *b, int n) {
    int count = 0;
    for (int i = 0; i < m; i++) {
        int j = 0;
        while (j < n && b[j] != a[i]) j++;
        count += j < n;
    }
    return count;
}

void find_intersection_values(const int *nums1, int m, const int *nums2, int n, int out[2]) {
    out[0] = found(nums1, m, nums2, n);
    out[1] = found(nums2, n, nums1, m);
}
//// v2
void find_intersection_values(const int *nums1, int m, const int *nums2, int n, int out[2]) {
    bool in1[101] = {false}, in2[101] = {false};
    for (int i = 0; i < m; i++) in1[nums1[i]] = true;
    for (int j = 0; j < n; j++) in2[nums2[j]] = true;
    out[0] = out[1] = 0;
    for (int i = 0; i < m; i++) out[0] += in2[nums1[i]];
    for (int j = 0; j < n; j++) out[1] += in1[nums2[j]];
}
//// test
TEST(examples) {
    int out[2];
    find_intersection_values(INTS(2, 3, 2), INTS(1, 2), out);
    CHECK_ARR(out, 2, 2, 1);
    find_intersection_values(INTS(4, 3, 2, 3, 1), INTS(2, 2, 5, 2, 3, 6), out);
    CHECK_ARR(out, 2, 3, 4);
    find_intersection_values(INTS(3, 4, 2, 3), INTS(1, 5), out);
    CHECK_ARR(out, 2, 0, 0);
}
