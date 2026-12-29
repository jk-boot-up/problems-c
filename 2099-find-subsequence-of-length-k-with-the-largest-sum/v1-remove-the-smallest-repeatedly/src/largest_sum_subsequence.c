#include "largest_sum_subsequence.h"

#include <stdlib.h>
#include <string.h>

#include "util.h"

void max_subsequence(const int *nums, int n, int k, int *out) {
    int *list = copy_ints(nums, n);
    while (n > k) {
        int smallest = 0;
        for (int i = 1; i < n; i++) {
            if (list[i] < list[smallest]) smallest = i;
        }
        memmove(list + smallest, list + smallest + 1, (size_t)(--n - smallest) * sizeof *list);
    }
    memcpy(out, list, (size_t)k * sizeof *out);
    free(list);
}
