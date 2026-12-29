#include "fair_candy_swap.h"

void fair_candy_swap(const int *alice_sizes, int m, const int *bob_sizes, int n, int out[2]) {
    int difference = 0;
    for (int i = 0; i < m; i++) difference -= alice_sizes[i];
    for (int j = 0; j < n; j++) difference += bob_sizes[j];
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (2 * (bob_sizes[j] - alice_sizes[i]) != difference) continue;
            out[0] = alice_sizes[i];
            out[1] = bob_sizes[j];
            return;
        }
    }
}
