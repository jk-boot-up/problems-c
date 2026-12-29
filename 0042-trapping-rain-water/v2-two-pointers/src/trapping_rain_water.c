#include "trapping_rain_water.h"

#include "util.h"

int trap(const int *height, int n) {
    int l = 0, r = n - 1, left_max = 0, right_max = 0, water = 0;
    while (l < r) {
        left_max = imax(left_max, height[l]);
        right_max = imax(right_max, height[r]);
        if (left_max < right_max) {
            water += left_max - height[l++];
        } else {
            water += right_max - height[r--];
        }
    }
    return water;
}
