#include "almost_missing.h"

#include <stdbool.h>

#include "util.h"

int largest_integer(const int *nums, int n, int k) {
    int count[51] = {0}, best = -1;
    for (int i = 0; i < n; i++) count[nums[i]]++;
    for (int i = 0; i < n; i++) {
        bool possible = k == n || (count[nums[i]] == 1 && (k == 1 || i == 0 || i == n - 1));
        if (possible) best = imax(best, nums[i]);
    }
    return best;
}
