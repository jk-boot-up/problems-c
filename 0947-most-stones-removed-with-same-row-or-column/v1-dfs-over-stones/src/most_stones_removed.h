#ifndef MOST_STONES_REMOVED_H
#define MOST_STONES_REMOVED_H

/* A stone {x, y} can be removed if another one shares its row or column. Returns how many of the n stones can go at most. */
int remove_stones(int (*stones)[2], int n);

#endif
