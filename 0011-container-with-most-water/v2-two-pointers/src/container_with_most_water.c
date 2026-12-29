#include "container_with_most_water.h"

#include "util.h"

int max_area(const int *height, int n) {
    int l = 0, r = n - 1, best = 0;
    while (l < r) {
        best = imax(best, imin(height[l], height[r]) * (r - l));
        if (height[l] < height[r]) {
            l++;
        } else {
            r--;
        }
    }
    return best;
}
