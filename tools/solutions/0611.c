//// h
/* Returns how many triplets of the numbers can be the sides of a triangle. */
int triangle_number(const int *nums, int n);
//// v1
int triangle_number(const int *nums, int n) {
    int *a = copy_ints(nums, n), total = 0;
    sort_ints(a, n);
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            for (int k = j + 1; k < n; k++) total += a[i] + a[j] > a[k];
        }
    }
    free(a);
    return total;
}
//// v2
int triangle_number(const int *nums, int n) {
    int *a = copy_ints(nums, n), total = 0;
    sort_ints(a, n);
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int lo = j + 1, hi = n;
            while (lo < hi) {
                int mid = lo + (hi - lo) / 2;
                if (a[mid] < a[i] + a[j]) lo = mid + 1; else hi = mid;
            }
            total += lo - j - 1;
        }
    }
    free(a);
    return total;
}
//// v3
int triangle_number(const int *nums, int n) {
    int *a = copy_ints(nums, n), total = 0;
    sort_ints(a, n);
    for (int c = n - 1; c >= 2; c--) {
        for (int lo = 0, hi = c - 1; lo < hi;) {
            if (a[lo] + a[hi] > a[c]) {
                total += hi - lo; /* also with every larger lo */
                hi--;
            } else {
                lo++;
            }
        }
    }
    free(a);
    return total;
}
//// test
TEST(examples) {
    CHECK_INT(3, triangle_number(INTS(2, 2, 3, 4)));
    CHECK_INT(4, triangle_number(INTS(4, 2, 3, 4)));
    CHECK_INT(0, triangle_number(INTS(0, 0, 0)));
    CHECK_INT(0, triangle_number(INTS(1, 2, 3)));
}
