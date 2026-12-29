#include "boats_to_save_people.h"

#include <stdlib.h>

#include "util.h"

int num_rescue_boats(const int *people, int n, int limit) {
    int *p = copy_ints(people, n), boats = 0;
    sort_ints(p, n);
    for (int l = 0, r = n - 1; l <= r; r--) {
        if (p[l] + p[r] <= limit) l++;
        boats++;
    }
    free(p);
    return boats;
}
