#include "container_with_most_water.h"

#include "util.h"

int max_area(const int *height, int n) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            best = imax(best, imin(height[i], height[j]) * (j - i));
        }
    }
    return best;
}
