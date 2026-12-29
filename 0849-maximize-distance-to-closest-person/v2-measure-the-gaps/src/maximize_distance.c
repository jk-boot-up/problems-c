#include "maximize_distance.h"

#include "util.h"

int max_dist_to_closest(const int *seats, int n) {
    int last = -1, best = 0;
    for (int i = 0; i < n; i++) {
        if (seats[i] == 0) continue;
        best = last < 0 ? i : imax(best, (i - last) / 2);
        last = i;
    }
    return imax(best, n - 1 - last);
}
