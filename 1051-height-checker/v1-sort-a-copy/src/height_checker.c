#include "height_checker.h"

#include <stdlib.h>

#include "util.h"

int height_checker(const int *heights, int n) {
    int *expected = copy_ints(heights, n), wrong = 0;
    sort_ints(expected, n);
    for (int i = 0; i < n; i++) wrong += heights[i] != expected[i];
    free(expected);
    return wrong;
}
