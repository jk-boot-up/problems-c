#include "distribute_elements.h"

#include <stdlib.h>
#include <string.h>

#include "vec.h"

void result_array(const int *nums, int n, int *out) {
    Vec a = {0}, b = {0};
    vec_push(&a, nums[0]);
    vec_push(&b, nums[1]);
    for (int i = 2; i < n; i++) vec_push(vec_top(&a) > vec_top(&b) ? &a : &b, nums[i]);
    memcpy(out, a.data, (size_t)a.len * sizeof *out);
    memcpy(out + a.len, b.data, (size_t)b.len * sizeof *out);
    vec_free(&a);
    vec_free(&b);
}
