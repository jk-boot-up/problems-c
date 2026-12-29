#include "majority_element.h"

#include <stdlib.h>

#include "util.h"

int majority_element(const int *nums, int n) {
    int *sorted = copy_ints(nums, n);
    sort_ints(sorted, n);
    int middle = sorted[n / 2];
    free(sorted);
    return middle;
}
