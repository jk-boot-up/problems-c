#include "couples_holding_hands.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int min_swaps_couples(const int *row, int n) {
    int *people = copy_ints(row, n), *seat = xmalloc((size_t)n * sizeof *seat), swaps = 0;
    for (int i = 0; i < n; i++) seat[people[i]] = i;
    for (int i = 0; i < n; i += 2) {
        int partner = people[i] ^ 1, other = people[i + 1], from = seat[partner];
        if (other == partner) continue;
        people[from] = other;
        seat[other] = from;
        people[i + 1] = partner;
        seat[partner] = i + 1;
        swaps++;
    }
    free(people);
    free(seat);
    return swaps;
}
