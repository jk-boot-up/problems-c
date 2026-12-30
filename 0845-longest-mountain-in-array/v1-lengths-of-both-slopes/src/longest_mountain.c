#include "longest_mountain.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int longest_mountain(const int *arr, int n) {
    int *up = xcalloc((size_t)n, sizeof *up), *down = xcalloc((size_t)n, sizeof *down), best = 0;
    for (int i = 1; i < n; i++) {
        if (arr[i - 1] < arr[i]) up[i] = up[i - 1] + 1;
    }
    for (int i = n - 2; i >= 0; i--) {
        if (arr[i] > arr[i + 1]) down[i] = down[i + 1] + 1;
    }
    for (int i = 0; i < n; i++) {
        if (up[i] > 0 && down[i] > 0) best = imax(best, up[i] + down[i] + 1);
    }
    free(up);
    free(down);
    return best;
}
