#include "rabbits_in_forest.h"

#include <stdlib.h>

#include "util.h"

int num_rabbits(const int *answers, int n) {
    int *sorted = copy_ints(answers, n), rabbits = 0;
    sort_ints(sorted, n);
    for (int i = 0; i < n;) {
        int others = sorted[i], end = i + others + 1; /* a color has room for others + 1 equal answers */
        rabbits += others + 1;
        while (i < n && i < end && sorted[i] == others) i++;
    }
    free(sorted);
    return rabbits;
}
