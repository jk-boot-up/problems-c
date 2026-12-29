#include "add_to_array_form.h"

#include "util.h"
#include "vec.h"

Vec add_to_array_form(const int *num, int n, int k) {
    Vec out = {0};
    for (int i = n - 1; i >= 0 || k > 0; i--) {
        if (i >= 0) k += num[i];
        vec_push(&out, k % 10);
        k /= 10;
    }
    for (int l = 0, r = out.len - 1; l < r; l++, r--) swap_int(&out.data[l], &out.data[r]);
    return out;
}
