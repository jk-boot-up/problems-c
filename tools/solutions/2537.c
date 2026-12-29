//// h
/* Returns the number of contiguous parts that contain at least k pairs of equal numbers. */
long long count_good(const int *nums, int n, int k);
//// v1
long long count_good(const int *nums, int n, int k) {
    long long good = 0;
    for (int i = 0; i < n; i++) {
        HashMap count = {0};
        long long pairs = 0;
        for (int j = i; j < n; j++) {
            pairs += (*map_at(&count, nums[j]))++;
            if (pairs < k) continue;
            good += n - j;
            break;
        }
        map_free(&count);
    }
    return good;
}
//// v2
long long count_good(const int *nums, int n, int k) {
    HashMap count = {0};
    long long pairs = 0, good = 0;
    int from = 0;
    for (int i = 0; i < n; i++) {
        pairs += (*map_at(&count, nums[i]))++;
        while (pairs >= k) pairs -= --*map_at(&count, nums[from++]);
        good += from;
    }
    map_free(&count);
    return good;
}
//// test
TEST(examples) {
    CHECK_INT(1, count_good(INTS(1, 1, 1, 1, 1), 10));
    CHECK_INT(4, count_good(INTS(3, 1, 4, 3, 2, 2, 4), 2));
    CHECK_INT(0, count_good(INTS(1, 2, 3), 1));
    CHECK_INT(3, count_good(INTS(1, 1, 1), 1));
}
