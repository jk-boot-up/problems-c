#include "array_nesting.h"

#include <stdlib.h>

#include "util.h"

int array_nesting(const int *nums, int n) {
    int *a = copy_ints(nums, n), best = 0;
    for (int i = 0; i < n; i++) {
        int length = 0;
        for (int j = i; a[j] != -1; length++) {
            int next = a[j];
            a[j] = -1; /* visited */
            j = next;
        }
        best = imax(best, length);
    }
    free(a);
    return best;
}
