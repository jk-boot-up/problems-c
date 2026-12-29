#include "arithmetic_progression.h"

#include <stdbool.h>
#include <stdlib.h>

#include "util.h"

bool can_make_arithmetic_progression(const int *arr, int n) {
    int *sorted = copy_ints(arr, n);
    sort_ints(sorted, n);
    bool possible = true;
    for (int i = 2; i < n; i++) possible &= sorted[i] - sorted[i - 1] == sorted[1] - sorted[0];
    free(sorted);
    return possible;
}
