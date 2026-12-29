#include "even_partitions.h"

int count_partitions(const int *nums, int n) {
    int total = 0;
    for (int i = 0; i < n; i++) total += nums[i];
    return total % 2 == 0 ? n - 1 : 0;
}
