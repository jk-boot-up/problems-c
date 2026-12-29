#include "search_insert_position.h"

int search_insert(const int *nums, int n, int target) {
    for (int i = 0; i < n; i++) {
        if (nums[i] >= target) return i;
    }
    return n;
}
