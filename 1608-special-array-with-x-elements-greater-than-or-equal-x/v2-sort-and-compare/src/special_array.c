#include "special_array.h"

#include <stdlib.h>

#include "util.h"

int special_array(const int *nums, int n) {
    int *sorted = copy_ints(nums, n), found = -1;
    sort_ints(sorted, n);
    for (int i = 0; i < n && found < 0; i++) {
        int x = n - i;
        if (sorted[i] >= x && (i == 0 || sorted[i - 1] < x)) found = x;
    }
    free(sorted);
    return found;
}
