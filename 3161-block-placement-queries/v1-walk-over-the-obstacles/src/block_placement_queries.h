#ifndef BLOCK_PLACEMENT_QUERIES_H
#define BLOCK_PLACEMENT_QUERIES_H

#include <stdbool.h>

/*
 * Each of the q queries is {1, x, 0}, which builds an obstacle at x > 0, never twice at the same place, or {2, x, size}. For
 * each of the second kind, writes to out whether a block of this size fits somewhere between 0 and x without an obstacle
 * inside; touching is fine. Returns the number of answers.
 */
int get_results(int (*queries)[3], int q, bool *out);

#endif
