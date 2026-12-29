//// h
/*
 * Returns the largest number of elements that can be ordered as x, x^2, x^4, ..., x^k, ..., x^4, x^2, x (k a power of two,
 * or just x).
 */
int maximum_length(const int *nums, int n);
//// v1
static int count(const int *nums, int n, long long x) {
    int copies = 0;
    for (int i = 0; i < n; i++) copies += nums[i] == x;
    return copies;
}

int maximum_length(const int *nums, int n) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        if (nums[i] == 1) {
            int ones = count(nums, n, 1);
            best = imax(best, ones % 2 == 1 ? ones : ones - 1);
            continue;
        }
        int length = 0, copies;
        for (long long x = nums[i]; (copies = count(nums, n, x)) >= 2; x *= x) length += 2;
        best = imax(best, copies == 1 ? length + 1 : length - 1);
    }
    return best;
}
//// v2
int maximum_length(const int *nums, int n) {
    HashMap count = {0};
    for (int i = 0; i < n; i++) ++*map_at(&count, nums[i]);
    int ones = (int)map_get(&count, 1, 0), best = ones % 2 == 1 ? ones : ones - 1;
    for (MapEntry *e = NULL; (e = map_next(&count, e));) {
        if (e->key == 1) continue;
        int length = 0;
        long long x = e->key;
        for (; map_get(&count, x, 0) >= 2; x *= x) length += 2;
        best = imax(best, map_has(&count, x) ? length + 1 : length - 1);
    }
    map_free(&count);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(3, maximum_length(INTS(5, 4, 1, 2, 2)));
    CHECK_INT(1, maximum_length(INTS(1, 3, 2, 4)));
    CHECK_INT(5, maximum_length(INTS(1, 1, 1, 1, 1, 1)));
    CHECK_INT(5, maximum_length(INTS(2, 2, 4, 4, 16, 16)));
    CHECK_INT(1, maximum_length(INTS(1000000000, 1000000000)));
}
