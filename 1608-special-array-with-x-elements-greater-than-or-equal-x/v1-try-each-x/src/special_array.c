#include "special_array.h"

int special_array(const int *nums, int n) {
    for (int x = 1; x <= n; x++) {
        int at_least = 0;
        for (int i = 0; i < n; i++) at_least += nums[i] >= x;
        if (at_least == x) return x;
    }
    return -1;
}
