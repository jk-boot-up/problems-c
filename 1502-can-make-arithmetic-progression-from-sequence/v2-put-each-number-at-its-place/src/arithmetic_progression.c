#include "arithmetic_progression.h"

#include <stdbool.h>
#include <stdlib.h>

#include "util.h"

/* Puts x at the index (x - min) / step for each number x; returns false if this is not possible. */
static bool place_all(int *a, int n, int min, int step) {
    for (int i = 0; i < n;) {
        if ((a[i] - min) % step != 0) return false;
        int place = (a[i] - min) / step;
        if (place == i) {
            i++;
            continue;
        }
        if (a[place] == a[i]) return false;
        swap_int(&a[place], &a[i]);
    }
    return true;
}

bool can_make_arithmetic_progression(const int *arr, int n) {
    int min = arr[0], max = arr[0];
    for (int i = 0; i < n; i++) {
        min = imin(min, arr[i]);
        max = imax(max, arr[i]);
    }
    if (min == max) return true;
    if ((max - min) % (n - 1) != 0) return false;
    int *copy = copy_ints(arr, n);
    bool possible = place_all(copy, n, min, (max - min) / (n - 1));
    free(copy);
    return possible;
}
