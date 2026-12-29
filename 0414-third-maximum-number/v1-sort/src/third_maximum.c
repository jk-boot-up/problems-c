#include "third_maximum.h"

#include <stdlib.h>

#include "util.h"

int third_max(const int *nums, int n) {
    int *sorted = copy_ints(nums, n), different = 1;
    sort_ints(sorted, n);
    int result = sorted[n - 1];
    for (int i = n - 2; i >= 0; i--) {
        if (sorted[i] == sorted[i + 1] || ++different < 3) continue;
        result = sorted[i];
        break;
    }
    free(sorted);
    return result;
}
