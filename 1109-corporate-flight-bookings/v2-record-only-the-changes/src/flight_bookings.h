#ifndef FLIGHT_BOOKINGS_H
#define FLIGHT_BOOKINGS_H

/*
 * Each of the count bookings is {first flight, last flight, seats per flight}. Writes the number of booked seats of each of
 * the n flights to seats.
 */
void corp_flight_bookings(int (*bookings)[3], int count, int n, int *seats);

#endif
