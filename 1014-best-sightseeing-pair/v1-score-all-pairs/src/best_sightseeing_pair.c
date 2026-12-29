#include "best_sightseeing_pair.h"

#include "util.h"

int max_score_sightseeing_pair(const int *values, int n) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) best = imax(best, values[i] + values[j] + i - j);
    }
    return best;
}
