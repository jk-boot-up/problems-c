//// h
/* Merges the sorted nums2 (n values) into nums1, which holds m sorted values followed by n free slots. */
void merge(int *nums1, int m, const int *nums2, int n);
//// v1
void merge(int *nums1, int m, const int *nums2, int n) {
    memcpy(nums1 + m, nums2, (size_t)n * sizeof *nums1);
    sort_ints(nums1, m + n);
}
//// v2
void merge(int *nums1, int m, const int *nums2, int n) {
    int i = m - 1, j = n - 1, k = m + n - 1;
    while (j >= 0) {
        if (i >= 0 && nums1[i] > nums2[j]) {
            nums1[k--] = nums1[i--];
        } else {
            nums1[k--] = nums2[j--];
        }
    }
}
//// test
TEST(merges_interleaved_values) {
    int nums1[] = {1, 2, 3, 0, 0, 0};
    merge(nums1, 3, INTS(2, 5, 6));
    CHECK_ARR(nums1, 6, 1, 2, 2, 3, 5, 6);
}

TEST(empty_second_array) {
    int nums1[] = {1}, nums2[1] = {0};
    merge(nums1, 1, nums2, 0);
    CHECK_ARR(nums1, 1, 1);
}

TEST(empty_first_array) {
    int nums1[] = {0};
    merge(nums1, 0, INTS(1));
    CHECK_ARR(nums1, 1, 1);
}

TEST(all_of_second_are_smaller) {
    int nums1[] = {4, 5, 6, 0, 0, 0};
    merge(nums1, 3, INTS(1, 2, 3));
    CHECK_ARR(nums1, 6, 1, 2, 3, 4, 5, 6);
}
