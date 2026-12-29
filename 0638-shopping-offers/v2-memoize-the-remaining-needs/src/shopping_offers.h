#ifndef SHOPPING_OFFERS_H
#define SHOPPING_OFFERS_H

/*
 * price[i] is the price of one piece of item i (n <= 6), needs[i] how many are wanted (up to 10). Each of the count offers
 * lists the number of pieces of each item and then its price. Returns the lowest price for exactly the needs.
 */
int shopping_offers(const int *price, int n, int count, int special[count][n + 1], const int *needs);

#endif
