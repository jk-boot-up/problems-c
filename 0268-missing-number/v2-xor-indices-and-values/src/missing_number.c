#include "missing_number.h"

int missing_number(const int *nums, int n) {
    int x = n;
    for (int i = 0; i < n; i++) x ^= i ^ nums[i];
    return x;
}
