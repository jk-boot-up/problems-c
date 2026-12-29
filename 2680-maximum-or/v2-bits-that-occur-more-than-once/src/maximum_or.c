#include "maximum_or.h"

#include "util.h"

long long maximum_or(const int *nums, int n, int k) {
    int all = 0, twice = 0; /* bits that occur, and that occur at least twice */
    long long best = 0;
    for (int i = 0; i < n; i++) {
        twice |= all & nums[i];
        all |= nums[i];
    }
    for (int i = 0; i < n; i++) best = lmax(best, twice | (all ^ nums[i]) | (long long)nums[i] << k);
    return best;
}
