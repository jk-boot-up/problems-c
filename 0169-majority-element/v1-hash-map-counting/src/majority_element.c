#include "majority_element.h"

#include "hash_map.h"

int majority_element(const int *nums, int n) {
    HashMap count = {0};
    int majority = nums[0];
    for (int i = 0; i < n; i++) {
        if (++*map_at(&count, nums[i]) > n / 2) {
            majority = nums[i];
            break;
        }
    }
    map_free(&count);
    return majority;
}
