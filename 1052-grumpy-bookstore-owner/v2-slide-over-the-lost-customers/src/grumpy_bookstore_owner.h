#ifndef GRUMPY_BOOKSTORE_OWNER_H
#define GRUMPY_BOOKSTORE_OWNER_H

/*
 * customers[i] come in minute i and are content if grumpy[i] is 0. Once, the owner can be friendly for the given number of
 * minutes in a row. Returns the largest possible number of content customers.
 */
int max_satisfied(const int *customers, const int *grumpy, int n, int minutes);

#endif
