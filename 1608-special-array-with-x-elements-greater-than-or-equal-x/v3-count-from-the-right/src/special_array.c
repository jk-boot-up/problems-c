#include "special_array.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int special_array(const int *nums, int n) {
    int *count = xcalloc((size_t)n + 1, sizeof *count), at_least = 0, found = -1;
    for (int i = 0; i < n; i++) count[imin(nums[i], n)]++;
    for (int x = n; x > 0 && found < 0; x--) {
        at_least += count[x];
        if (at_least == x) found = x;
    }
    free(count);
    return found;
}
