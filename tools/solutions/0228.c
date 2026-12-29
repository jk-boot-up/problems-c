//// h
/* Returns the ranges of consecutive values in the sorted nums, as "a->b" or "a". The caller frees them. */
StrVec summary_ranges(const int *nums, int n);
//// v1
StrVec summary_ranges(const int *nums, int n) {
    StrVec out = {0};
    for (int i = 0; i < n; ) {
        int j = i;
        while (j + 1 < n && nums[j + 1] - 1 == nums[j]) j++;
        StrBuf range = {0};
        sb_int(&range, nums[i]);
        if (j > i) {
            sb_str(&range, "->");
            sb_int(&range, nums[j]);
        }
        strvec_push(&out, sb_take(&range));
        i = j + 1;
    }
    return out;
}
//// v2
static bool in_run(const int *nums, int n, int start, int i) {
    return i < n && (long long)nums[i] - nums[start] == i - start;
}

StrVec summary_ranges(const int *nums, int n) {
    StrVec out = {0};
    for (int start = 0; start < n; ) {
        int step = 1;
        while (in_run(nums, n, start, start + step)) step *= 2;
        int end = start + step / 2;
        for (; step > 0; step /= 2) {
            if (in_run(nums, n, start, end + step)) end += step;
        }
        StrBuf range = {0};
        sb_int(&range, nums[start]);
        if (end > start) {
            sb_str(&range, "->");
            sb_int(&range, nums[end]);
        }
        strvec_push(&out, sb_take(&range));
        start = end + 1;
    }
    return out;
}
//// test
TEST(example1) {
    CHECK_STRVEC("[0->2,4->5,7]", summary_ranges(INTS(0, 1, 2, 4, 5, 7)));
}

TEST(example2) {
    CHECK_STRVEC("[0,2->4,6,8->9]", summary_ranges(INTS(0, 2, 3, 4, 6, 8, 9)));
}

TEST(empty) {
    CHECK_STRVEC("[]", summary_ranges(NULL, 0));
}
