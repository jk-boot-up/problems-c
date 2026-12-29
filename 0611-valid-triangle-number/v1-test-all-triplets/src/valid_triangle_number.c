#include "valid_triangle_number.h"

#include <stdlib.h>

#include "util.h"

int triangle_number(const int *nums, int n) {
    int *a = copy_ints(nums, n), total = 0;
    sort_ints(a, n);
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            for (int k = j + 1; k < n; k++) total += a[i] + a[j] > a[k];
        }
    }
    free(a);
    return total;
}
