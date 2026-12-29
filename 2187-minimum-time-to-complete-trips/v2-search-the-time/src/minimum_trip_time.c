#include "minimum_trip_time.h"

#include <limits.h>

#include "util.h"

long long minimum_time(const int *time, int n, int total_trips) {
    int fastest = INT_MAX;
    for (int i = 0; i < n; i++) fastest = imin(fastest, time[i]);
    long long lo = fastest, hi = (long long)fastest * total_trips;
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2, trips = 0;
        for (int i = 0; i < n; i++) trips += mid / time[i];
        if (trips >= total_trips) hi = mid; else lo = mid + 1;
    }
    return lo;
}
