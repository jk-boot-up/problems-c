#include "good_array.h"

#include <stdbool.h>

bool is_good_array(const int *nums, int n) {
    int gcd = 0;
    for (int i = 0; i < n && gcd != 1; i++) {
        for (int x = nums[i]; x > 0;) {
            int rest = gcd % x;
            gcd = x;
            x = rest;
        }
    }
    return gcd == 1;
}
