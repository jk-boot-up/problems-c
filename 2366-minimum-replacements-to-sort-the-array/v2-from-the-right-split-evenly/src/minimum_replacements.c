#include "minimum_replacements.h"

long long minimum_replacement(const int *nums, int n) {
    long long operations = 0;
    int limit = nums[n - 1]; /* no part on the left may be larger */
    for (int i = n - 2; i >= 0; i--) {
        int parts = (nums[i] + limit - 1) / limit; /* rounded up */
        operations += parts - 1;
        limit = nums[i] / parts;
    }
    return operations;
}
