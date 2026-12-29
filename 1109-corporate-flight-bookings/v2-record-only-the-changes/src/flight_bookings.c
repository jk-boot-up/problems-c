#include "flight_bookings.h"

#include <stdlib.h>
#include <string.h>

void corp_flight_bookings(int (*bookings)[3], int count, int n, int *seats) {
    memset(seats, 0, (size_t)n * sizeof *seats);
    for (int i = 0; i < count; i++) {
        seats[bookings[i][0] - 1] += bookings[i][2];
        if (bookings[i][1] < n) seats[bookings[i][1]] -= bookings[i][2];
    }
    for (int f = 1; f < n; f++) seats[f] += seats[f - 1];
}
