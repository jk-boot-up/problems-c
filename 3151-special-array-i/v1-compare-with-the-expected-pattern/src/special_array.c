#include "special_array.h"

#include <stdbool.h>

bool is_array_special(const int *nums, int n) {
    for (int i = 0; i < n; i++) {
        if ((nums[i] + i) % 2 != nums[0] % 2) return false;
    }
    return true;
}
