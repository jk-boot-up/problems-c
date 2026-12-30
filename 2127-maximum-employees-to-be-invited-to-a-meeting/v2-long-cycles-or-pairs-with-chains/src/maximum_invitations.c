#include "maximum_invitations.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int maximum_invitations(const int *favorite, int n) {
    int *fans = xcalloc((size_t)n, sizeof *fans), *chain = xcalloc((size_t)n, sizeof *chain); /* longest chain up to a person */
    int *queue = xmalloc((size_t)n * sizeof *queue), tail = 0, longest = 0, pairs = 0;
    for (int i = 0; i < n; i++) fans[favorite[i]]++;
    for (int i = 0; i < n; i++) {
        if (fans[i] == 0) queue[tail++] = i;
    }
    for (int head = 0; head < tail; head++) {
        int i = queue[head], f = favorite[i];
        fans[i] = -1; /* not on a cycle */
        chain[f] = imax(chain[f], chain[i] + 1);
        if (--fans[f] == 0) queue[tail++] = f;
    }
    for (int i = 0; i < n; i++) {
        int length = 0;
        for (int j = i; fans[j] > 0; j = favorite[j]) {
            fans[j] = -1;
            length++;
        }
        if (length == 2) pairs += 2 + chain[i] + chain[favorite[i]];
        else longest = imax(longest, length);
    }
    free(fans);
    free(chain);
    free(queue);
    return imax(longest, pairs);
}
