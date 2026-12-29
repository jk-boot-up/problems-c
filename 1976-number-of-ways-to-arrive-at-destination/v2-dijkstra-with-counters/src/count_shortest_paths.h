#ifndef COUNT_SHORTEST_PATHS_H
#define COUNT_SHORTEST_PATHS_H

/*
 * Each of the m roads {a, b, minutes} links two of the n places in both directions. Returns the number of fastest ways from
 * place 0 to place n - 1, modulo 1,000,000,007.
 */
int count_paths(int n, int (*roads)[3], int m);

#endif
