#include "trapping_rain_water.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int trap(const int *height, int n) {
    int *left_max = xmalloc((size_t)n * sizeof *left_max);
    int *right_max = xmalloc((size_t)n * sizeof *right_max);
    for (int i = 0; i < n; i++) left_max[i] = imax(i > 0 ? left_max[i - 1] : 0, height[i]);
    for (int i = n - 1; i >= 0; i--) right_max[i] = imax(i < n - 1 ? right_max[i + 1] : 0, height[i]);
    int water = 0;
    for (int i = 0; i < n; i++) water += imin(left_max[i], right_max[i]) - height[i];
    free(left_max);
    free(right_max);
    return water;
}
