#include "sorted_and_rotated.h"

#include <stdbool.h>

bool check(const int *nums, int n) {
    int drops = 0;
    for (int i = 0; i < n; i++) drops += nums[i] > nums[(i + 1) % n];
    return drops <= 1;
}
