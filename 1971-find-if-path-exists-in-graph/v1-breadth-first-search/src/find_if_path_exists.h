#ifndef FIND_IF_PATH_EXISTS_H
#define FIND_IF_PATH_EXISTS_H

#include <stdbool.h>

/* The edges join nodes from 0 to n - 1 in both directions. Returns whether there is a way from source to destination. */
bool valid_path(int n, int (*edges)[2], int count, int source, int destination);

#endif
