#include "highest_altitude.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int largest_altitude(const int *gain, int n) {
    int *altitude = xcalloc((size_t)n + 1, sizeof *altitude);
    for (int i = 0; i < n; i++) altitude[i + 1] = altitude[i] + gain[i];
    int best = altitude[0];
    for (int i = 1; i <= n; i++) best = imax(best, altitude[i]);
    free(altitude);
    return best;
}
