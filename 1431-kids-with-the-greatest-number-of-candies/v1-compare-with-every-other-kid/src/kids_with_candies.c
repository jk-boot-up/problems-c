#include "kids_with_candies.h"

#include <stdbool.h>

void kids_with_candies(const int *candies, int n, int extra_candies, bool *out) {
    for (int i = 0; i < n; i++) {
        out[i] = true;
        for (int j = 0; j < n; j++) {
            if (candies[j] > candies[i] + extra_candies) out[i] = false;
        }
    }
}
