#ifndef FINAL_PRICES_H
#define FINAL_PRICES_H

/* Writes to out[i] the price i minus the first later price that is not higher, if there is one. */
void final_prices(const int *prices, int n, int *out);

#endif
