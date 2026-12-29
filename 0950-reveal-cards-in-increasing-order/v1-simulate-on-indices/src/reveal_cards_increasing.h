#ifndef REVEAL_CARDS_INCREASING_H
#define REVEAL_CARDS_INCREASING_H

/*
 * The top card is shown and removed, the next one goes to the bottom, and so on. Writes to out the order of the deck in
 * which the cards are shown in ascending order.
 */
void deck_revealed_increasing(const int *deck, int n, int *out);

#endif
