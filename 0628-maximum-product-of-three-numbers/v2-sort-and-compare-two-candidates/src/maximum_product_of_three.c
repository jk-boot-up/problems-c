#include "maximum_product_of_three.h"

#include <stdlib.h>

#include "util.h"

int maximum_product(const int *nums, int n) {
    int *a = copy_ints(nums, n);
    sort_ints(a, n);
    int best = imax(a[n - 1] * a[n - 2] * a[n - 3], a[0] * a[1] * a[n - 1]);
    free(a);
    return best;
}
