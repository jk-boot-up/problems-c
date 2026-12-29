#include "find_all_duplicates.h"

#include <stdlib.h>

#include "util.h"
#include "vec.h"

Vec find_duplicates(const int *nums, int n) {
    int *a = copy_ints(nums, n);
    Vec out = {0};
    for (int k = 0; k < n; k++) {
        int i = abs(a[k]) - 1;
        if (a[i] < 0) vec_push(&out, i + 1);
        else a[i] = -a[i];
    }
    free(a);
    return out;
}
