#include "maximum_invitations.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int maximum_invitations(const int *favorite, int n) {
    int *chain = xcalloc((size_t)n, sizeof *chain);    /* longest chain that ends at a person of a pair */
    int *seen_by = xcalloc((size_t)n, sizeof *seen_by); /* 1 + the last start that visited each person */
    int longest = 0, pairs = 0;
    for (int start = 0; start < n; start++) {
        int at = start, steps = 0;
        while (seen_by[at] != start + 1 && favorite[favorite[at]] != at) {
            seen_by[at] = start + 1;
            at = favorite[at];
            steps++;
        }
        if (favorite[favorite[at]] == at) chain[at] = imax(chain[at], steps + 1);
        else if (at == start) longest = imax(longest, steps);
    }
    for (int i = 0; i < n; i++) pairs += chain[i];
    free(chain);
    free(seen_by);
    return imax(longest, pairs);
}
