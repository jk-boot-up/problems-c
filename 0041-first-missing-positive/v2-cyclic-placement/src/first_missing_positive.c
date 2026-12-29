#include "first_missing_positive.h"

#include <stdlib.h>

#include "util.h"

int first_missing_positive(const int *nums, int n) {
    int *a = copy_ints(nums, n);
    for (int i = 0; i < n; i++) { /* put every value v from 1 to n at index v - 1 */
        while (a[i] >= 1 && a[i] <= n && a[a[i] - 1] != a[i]) swap_int(&a[i], &a[a[i] - 1]);
    }
    int i = 0;
    while (i < n && a[i] == i + 1) i++;
    free(a);
    return i + 1;
}
