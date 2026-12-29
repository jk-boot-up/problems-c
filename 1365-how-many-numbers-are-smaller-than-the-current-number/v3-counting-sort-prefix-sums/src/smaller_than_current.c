#include "smaller_than_current.h"

void smaller_numbers_than_current(const int *nums, int n, int *out) {
    int less[102] = {0}; /* less[x] = numbers below x */
    for (int i = 0; i < n; i++) less[nums[i] + 1]++;
    for (int x = 1; x < 102; x++) less[x] += less[x - 1];
    for (int i = 0; i < n; i++) out[i] = less[nums[i]];
}
