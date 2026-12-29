#include "contains_duplicate.h"

#include <stdbool.h>
#include <stdlib.h>

#include "util.h"

bool contains_duplicate(const int *nums, int n) {
    int *a = copy_ints(nums, n);
    sort_ints(a, n);
    bool found = false;
    for (int i = 1; i < n && !found; i++) found = a[i] == a[i - 1];
    free(a);
    return found;
}
