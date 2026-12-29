#include "largest_rectangle_histogram.h"

#include "util.h"

int largest_rectangle_area(const int *heights, int n) {
    int best = 0;
    for (int left = 0; left < n; left++) {
        int lowest = heights[left];
        for (int right = left; right < n; right++) {
            lowest = imin(lowest, heights[right]);
            best = imax(best, lowest * (right - left + 1));
        }
    }
    return best;
}
