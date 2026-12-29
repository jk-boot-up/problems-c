//// h
/*
 * Each of the count bookings is {first flight, last flight, seats per flight}. Writes the number of booked seats of each of
 * the n flights to seats.
 */
void corp_flight_bookings(int (*bookings)[3], int count, int n, int *seats);
//// v1
void corp_flight_bookings(int (*bookings)[3], int count, int n, int *seats) {
    memset(seats, 0, (size_t)n * sizeof *seats);
    for (int i = 0; i < count; i++) {
        for (int f = bookings[i][0] - 1; f < bookings[i][1]; f++) seats[f] += bookings[i][2];
    }
}
//// v2
void corp_flight_bookings(int (*bookings)[3], int count, int n, int *seats) {
    memset(seats, 0, (size_t)n * sizeof *seats);
    for (int i = 0; i < count; i++) {
        seats[bookings[i][0] - 1] += bookings[i][2];
        if (bookings[i][1] < n) seats[bookings[i][1]] -= bookings[i][2];
    }
    for (int f = 1; f < n; f++) seats[f] += seats[f - 1];
}
//// test
TEST(examples) {
    int seats[5];
    corp_flight_bookings(ROWS(3, {1, 2, 10}, {2, 3, 20}, {2, 5, 25}), 5, seats);
    CHECK_ARR(seats, 5, 10, 55, 45, 25, 25);
    corp_flight_bookings(ROWS(3, {1, 2, 10}, {2, 2, 15}), 2, seats);
    CHECK_ARR(seats, 2, 10, 25);
    corp_flight_bookings(ROWS(3, {2, 2, 7}), 3, seats);
    CHECK_ARR(seats, 3, 0, 7, 0);
}
