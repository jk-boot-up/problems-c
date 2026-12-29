#include "single_number.h"

int single_number(const int *nums, int n) {
    int x = 0;
    for (int i = 0; i < n; i++) x ^= nums[i];
    return x;
}
