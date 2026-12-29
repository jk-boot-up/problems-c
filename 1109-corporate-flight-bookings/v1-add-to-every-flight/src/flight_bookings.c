#include "flight_bookings.h"

#include <stdlib.h>
#include <string.h>

void corp_flight_bookings(int (*bookings)[3], int count, int n, int *seats) {
    memset(seats, 0, (size_t)n * sizeof *seats);
    for (int i = 0; i < count; i++) {
        for (int f = bookings[i][0] - 1; f < bookings[i][1]; f++) seats[f] += bookings[i][2];
    }
}
