#include "single_element_sorted.h"

int single_non_duplicate(const int *nums, int n) {
    int x = 0;
    for (int i = 0; i < n; i++) x ^= nums[i];
    return x;
}
