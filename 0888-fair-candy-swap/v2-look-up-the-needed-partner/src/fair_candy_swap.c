#include "fair_candy_swap.h"

#include "hash_map.h"

void fair_candy_swap(const int *alice_sizes, int m, const int *bob_sizes, int n, int out[2]) {
    int difference = 0;
    HashMap bob = {0};
    for (int i = 0; i < m; i++) difference -= alice_sizes[i];
    for (int j = 0; j < n; j++) {
        difference += bob_sizes[j];
        map_add(&bob, bob_sizes[j]);
    }
    for (int i = 0; i < m; i++) {
        int partner = alice_sizes[i] + difference / 2;
        if (!map_has(&bob, partner)) continue;
        out[0] = alice_sizes[i];
        out[1] = partner;
        break;
    }
    map_free(&bob);
}
