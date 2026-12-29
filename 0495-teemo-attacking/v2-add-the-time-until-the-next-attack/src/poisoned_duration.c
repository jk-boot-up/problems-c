#include "poisoned_duration.h"

#include "util.h"

int find_poisoned_duration(const int *time_series, int n, int duration) {
    int total = duration;
    for (int i = 1; i < n; i++) total += imin(duration, time_series[i] - time_series[i - 1]);
    return total;
}
