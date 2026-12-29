#include "max_product_of_two.h"

#include <stdlib.h>

#include "util.h"

int max_product(const int *nums, int n) {
    int *sorted = copy_ints(nums, n);
    sort_ints(sorted, n);
    int product = (sorted[n - 1] - 1) * (sorted[n - 2] - 1);
    free(sorted);
    return product;
}
