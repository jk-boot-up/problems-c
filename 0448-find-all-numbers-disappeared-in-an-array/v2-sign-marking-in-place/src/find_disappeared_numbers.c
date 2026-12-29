#include "find_disappeared_numbers.h"

#include <stdlib.h>

#include "util.h"
#include "vec.h"

Vec find_disappeared_numbers(const int *nums, int n) {
    int *a = copy_ints(nums, n);
    for (int k = 0; k < n; k++) {
        int i = abs(a[k]) - 1;
        if (a[i] > 0) a[i] = -a[i];
    }
    Vec out = {0};
    for (int i = 0; i < n; i++) {
        if (a[i] > 0) vec_push(&out, i + 1);
    }
    free(a);
    return out;
}
