#include "furthest_houses.h"

#include "util.h"

int max_distance(const int *colors, int n) {
    int last = n - 1, best = 0;
    for (int i = 0; i < n; i++) {
        if (colors[i] != colors[0]) best = imax(best, i);
        if (colors[i] != colors[last]) best = imax(best, last - i);
    }
    return best;
}
