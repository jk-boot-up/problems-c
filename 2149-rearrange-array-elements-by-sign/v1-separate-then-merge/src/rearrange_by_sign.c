#include "rearrange_by_sign.h"

#include "vec.h"

void rearrange_array(const int *nums, int n, int *out) {
    Vec positive = {0}, negative = {0};
    for (int i = 0; i < n; i++) vec_push(nums[i] > 0 ? &positive : &negative, nums[i]);
    for (int i = 0; i < positive.len; i++) {
        out[2 * i] = positive.data[i];
        out[2 * i + 1] = negative.data[i];
    }
    vec_free(&positive);
    vec_free(&negative);
}
