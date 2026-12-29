#include "maximize_greatness.h"

#include <stdlib.h>

#include "util.h"

int maximize_greatness(const int *nums, int n) {
    int *sorted = copy_ints(nums, n), beaten = 0;
    sort_ints(sorted, n);
    for (int i = 0; i < n; i++) beaten += sorted[i] > sorted[beaten];
    free(sorted);
    return beaten;
}
