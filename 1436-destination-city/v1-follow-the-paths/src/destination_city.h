#ifndef DESTINATION_CITY_H
#define DESTINATION_CITY_H

/*
 * The n paths {from, to} form a line without a loop. Returns the city at the end, from which no path begins; the string
 * still belongs to the paths.
 */
const char *dest_city(char *(*paths)[2], int n);

#endif
