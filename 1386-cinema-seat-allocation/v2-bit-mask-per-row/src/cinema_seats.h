#ifndef CINEMA_SEATS_H
#define CINEMA_SEATS_H

/*
 * A cinema has n rows with the seats 1 to 10. A family of four needs the seats 2-5, 4-7 or 6-9 of one row. Returns how many
 * families fit; the count reserved seats {row, seat} are taken.
 */
int max_number_of_families(int n, int (*reserved)[2], int count);

#endif
