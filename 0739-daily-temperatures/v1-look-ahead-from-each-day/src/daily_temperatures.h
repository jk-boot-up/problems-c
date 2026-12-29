#ifndef DAILY_TEMPERATURES_H
#define DAILY_TEMPERATURES_H

/* Writes to out[i] the number of days from day i until a warmer one, or 0 if there is none. */
void daily_temperatures(const int *temperatures, int n, int *out);

#endif
