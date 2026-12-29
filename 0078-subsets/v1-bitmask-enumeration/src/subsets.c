#include "subsets.h"

#include "vec.h"

Vec2 subsets(const int *nums, int n) {
    Vec2 out = {0};
    for (int mask = 0; mask < (1 << n); mask++) {
        Vec s = {0};
        for (int i = 0; i < n; i++) {
            if (mask >> i & 1) vec_push(&s, nums[i]);
        }
        vec2_push(&out, s);
    }
    return out;
}
