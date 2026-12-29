#include "summary_ranges.h"

#include "vec.h"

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
