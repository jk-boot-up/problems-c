#include "maximum_width_ramp.h"

#include "util.h"
#include "vec.h"

int max_width_ramp(const int *nums, int n) {
    Vec starts = {0};
    for (int i = 0; i < n; i++) {
        if (starts.len == 0 || nums[i] < nums[vec_top(&starts)]) vec_push(&starts, i);
    }
    int best = 0;
    for (int j = n - 1; j > best; j--) {
        while (starts.len > 0 && nums[vec_top(&starts)] <= nums[j]) best = imax(best, j - vec_pop(&starts));
    }
    vec_free(&starts);
    return best;
}
