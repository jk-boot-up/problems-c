#include "increasing_triplet.h"

#include <stdbool.h>
#include <stdlib.h>

#include "util.h"

bool increasing_triplet(const int *nums, int n) {
    int *least = copy_ints(nums, n), *greatest = copy_ints(nums, n);
    for (int i = 1; i < n; i++) least[i] = imin(least[i - 1], nums[i]);
    for (int i = n - 2; i >= 0; i--) greatest[i] = imax(greatest[i + 1], nums[i]);
    bool found = false;
    for (int i = 0; i < n && !found; i++) found = least[i] < nums[i] && nums[i] < greatest[i];
    free(least);
    free(greatest);
    return found;
}
