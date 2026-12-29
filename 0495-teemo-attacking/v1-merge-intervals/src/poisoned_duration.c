#include "poisoned_duration.h"

#include "util.h"

int find_poisoned_duration(const int *time_series, int n, int duration) {
    int total = 0, end = 0;
    for (int i = 0; i < n; i++) {
        int t = time_series[i];
        total += t + duration - imax(end, t);
        end = t + duration;
    }
    return total;
}
