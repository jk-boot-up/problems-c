#ifndef SKIPLIST_H
#define SKIPLIST_H

#include <stdbool.h>

/* A sorted collection of numbers >= 0 that may contain a number several times. Release it with skiplist_free. */
typedef struct Skiplist Skiplist;

Skiplist *skiplist_create(void);
bool skiplist_search(const Skiplist *list, int target);
void skiplist_add(Skiplist *list, int num);
/* Removes num once; returns false if it is not there. */
bool skiplist_erase(Skiplist *list, int num);
void skiplist_free(Skiplist *list);

#endif
