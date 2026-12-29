#ifndef PATH_EXISTENCE_H
#define PATH_EXISTENCE_H

#include <stdbool.h>

/*
 * nums is sorted; an edge links two of the n nodes if their numbers differ by at most max_diff. Writes for each of the q
 * queries {u, v} to out whether there is a path from u to v.
 */
void path_existence_queries(int n, const int *nums, int max_diff, int (*queries)[2], int q, bool *out);

#endif
