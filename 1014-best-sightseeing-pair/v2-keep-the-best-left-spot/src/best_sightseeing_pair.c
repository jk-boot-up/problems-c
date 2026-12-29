#include "best_sightseeing_pair.h"

#include "util.h"

int max_score_sightseeing_pair(const int *values, int n) {
    int left = values[0], best = 0; /* left: largest values[i] + i so far */
    for (int j = 1; j < n; j++) {
        best = imax(best, left + values[j] - j);
        left = imax(left, values[j] + j);
    }
    return best;
}
