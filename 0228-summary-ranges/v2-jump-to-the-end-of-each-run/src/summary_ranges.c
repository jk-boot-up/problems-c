#include "summary_ranges.h"

#include <stdbool.h>

#include "vec.h"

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
