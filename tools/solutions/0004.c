//// h
/* Returns the median of all values in two sorted arrays, at least one of which is not empty. */
double find_median_sorted_arrays(const int *nums1, int n1, const int *nums2, int n2);
//// v1
double find_median_sorted_arrays(const int *nums1, int n1, const int *nums2, int n2) {
    int total = n1 + n2, i = 0, j = 0, prev = 0, cur = 0;
    for (int k = 0; k <= total / 2; k++) {
        prev = cur;
        if (j >= n2 || (i < n1 && nums1[i] <= nums2[j])) cur = nums1[i++];
        else cur = nums2[j++];
    }
    return total % 2 == 1 ? cur : (prev + (double)cur) / 2;
}
//// v2
double find_median_sorted_arrays(const int *nums1, int n1, const int *nums2, int n2) {
    if (n1 > n2) return find_median_sorted_arrays(nums2, n2, nums1, n1); /* search in the shorter array */
    int half = (n1 + n2 + 1) / 2, lo = 0, hi = n1;
    while (true) {
        int i = lo + (hi - lo) / 2, j = half - i; /* i and j values belong to the left half */
        int a_left = i == 0 ? INT_MIN : nums1[i - 1], a_right = i == n1 ? INT_MAX : nums1[i];
        int b_left = j == 0 ? INT_MIN : nums2[j - 1], b_right = j == n2 ? INT_MAX : nums2[j];
        if (a_left > b_right) {
            hi = i - 1;
        } else if (b_left > a_right) {
            lo = i + 1;
        } else {
            int left_max = imax(a_left, b_left);
            if ((n1 + n2) % 2 == 1) return left_max;
            return (left_max + (double)imin(a_right, b_right)) / 2;
        }
    }
}
//// test
TEST(odd) {
    CHECK_NEAR(2.0, find_median_sorted_arrays(INTS(1, 3), INTS(2)));
}

TEST(even) {
    CHECK_NEAR(2.5, find_median_sorted_arrays(INTS(1, 2), INTS(3, 4)));
}

TEST(one_empty) {
    CHECK_NEAR(3.0, find_median_sorted_arrays(NULL, 0, INTS(1, 3, 5)));
}

TEST(interleaved) {
    CHECK_NEAR(4.5, find_median_sorted_arrays(INTS(1, 3, 5, 7), INTS(2, 4, 6, 8)));
}
