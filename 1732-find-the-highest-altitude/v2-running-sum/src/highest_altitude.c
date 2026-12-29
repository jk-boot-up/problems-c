#include "highest_altitude.h"

#include "util.h"

int largest_altitude(const int *gain, int n) {
    int altitude = 0, best = 0;
    for (int i = 0; i < n; i++) {
        altitude += gain[i];
        best = imax(best, altitude);
    }
    return best;
}
