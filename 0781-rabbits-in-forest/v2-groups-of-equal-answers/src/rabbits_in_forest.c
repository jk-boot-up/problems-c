#include "rabbits_in_forest.h"

#include "hash_map.h"

int num_rabbits(const int *answers, int n) {
    HashMap places = {0}; /* answer -> rabbits that still fit into the last group */
    int rabbits = 0;
    for (int i = 0; i < n; i++) {
        long long *left = map_at(&places, answers[i]);
        if (*left == 0) { /* a new group */
            rabbits += answers[i] + 1;
            *left = answers[i];
        } else {
            --*left;
        }
    }
    map_free(&places);
    return rabbits;
}
