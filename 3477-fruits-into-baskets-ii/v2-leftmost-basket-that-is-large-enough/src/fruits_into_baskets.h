#ifndef FRUITS_INTO_BASKETS_H
#define FRUITS_INTO_BASKETS_H

/*
 * Each fruit goes to the leftmost free basket that is large enough; a basket takes one kind. Both arrays have n numbers.
 * Returns the number of fruits without a basket.
 */
int num_of_unplaced_fruits(const int *fruits, const int *baskets, int n);

#endif
