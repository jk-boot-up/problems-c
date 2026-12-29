#ifndef SMALLEST_INFINITE_SET_H
#define SMALLEST_INFINITE_SET_H

/* At the beginning, the set holds all numbers from 1 on. Release it with smallest_infinite_set_free. */
typedef struct SmallestInfiniteSet SmallestInfiniteSet;

SmallestInfiniteSet *smallest_infinite_set_create(void);
/* Removes and returns the smallest number. */
int smallest_infinite_set_pop_smallest(SmallestInfiniteSet *s);
/* Puts num back; does nothing if it is in the set. */
void smallest_infinite_set_add_back(SmallestInfiniteSet *s, int num);
void smallest_infinite_set_free(SmallestInfiniteSet *s);

#endif
