#include "furthest_houses.h"

#include "util.h"

int max_distance(const int *colors, int n) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (colors[i] != colors[j]) best = imax(best, j - i);
        }
    }
    return best;
}
