//// h
/* Finds the two values that add up to target and stores their indices in out, the smaller one first. */
void two_sum(const int *nums, int n, int target, int out[2]);
//// v1
void two_sum(const int *nums, int n, int target, int out[2]) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (nums[i] + nums[j] == target) {
                out[0] = i;
                out[1] = j;
                return;
            }
        }
    }
}
//// v2
void two_sum(const int *nums, int n, int target, int out[2]) {
    HashMap seen = {0}; /* value -> index */
    for (int i = 0; i < n; i++) {
        long long *j = map_find(&seen, (long long)target - nums[i]);
        if (j) {
            out[0] = (int)*j;
            out[1] = i;
            break;
        }
        map_put(&seen, nums[i], i);
    }
    map_free(&seen);
}
//// test
TEST(example1) {
    int out[2];
    two_sum(INTS(2, 7, 11, 15), 9, out);
    CHECK_ARR(out, 2, 0, 1);
}

TEST(example2) {
    int out[2];
    two_sum(INTS(3, 2, 4), 6, out);
    CHECK_ARR(out, 2, 1, 2);
}

TEST(duplicates) {
    int out[2];
    two_sum(INTS(3, 3), 6, out);
    CHECK_ARR(out, 2, 0, 1);
}
