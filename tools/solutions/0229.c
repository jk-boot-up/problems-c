//// h
/* Returns the values (at most two) that occur more than n / 3 times. The caller frees them. */
Vec majority_element(const int *nums, int n);
//// v1
Vec majority_element(const int *nums, int n) {
    HashMap count = {0};
    Vec out = {0};
    for (int i = 0; i < n; i++) {
        if (++*map_at(&count, nums[i]) == n / 3 + 1) vec_push(&out, nums[i]);
    }
    map_free(&count);
    return out;
}
//// v2
Vec majority_element(const int *nums, int n) {
    int c1 = 0, c2 = 1, n1 = 0, n2 = 0; /* two candidates and their votes */
    for (int i = 0; i < n; i++) {
        int x = nums[i];
        if (x == c1) {
            n1++;
        } else if (x == c2) {
            n2++;
        } else if (n1 == 0) {
            c1 = x;
            n1 = 1;
        } else if (n2 == 0) {
            c2 = x;
            n2 = 1;
        } else {
            n1--;
            n2--;
        }
    }
    n1 = n2 = 0;
    for (int i = 0; i < n; i++) { /* count them, since a candidate may have too few votes */
        if (nums[i] == c1) n1++;
        else if (nums[i] == c2) n2++;
    }
    Vec out = {0};
    if (n1 > n / 3) vec_push(&out, c1);
    if (n2 > n / 3) vec_push(&out, c2);
    return out;
}
//// test
TEST(examples) {
    CHECK_VEC("[3]", majority_element(INTS(3, 2, 3)));
    CHECK_VEC("[1]", majority_element(INTS(1)));
    Vec both = majority_element(INTS(1, 2));
    sort_ints(both.data, both.len);
    CHECK_VEC("[1,2]", both);
}

TEST(zeros) {
    CHECK_VEC("[0]", majority_element(INTS(0, 0, 0)));
}
