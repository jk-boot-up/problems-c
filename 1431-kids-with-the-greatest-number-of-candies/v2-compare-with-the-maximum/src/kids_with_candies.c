#include "kids_with_candies.h"

#include <stdbool.h>

#include "util.h"

void kids_with_candies(const int *candies, int n, int extra_candies, bool *out) {
    int max = 0;
    for (int i = 0; i < n; i++) max = imax(max, candies[i]);
    for (int i = 0; i < n; i++) out[i] = candies[i] + extra_candies >= max;
}
