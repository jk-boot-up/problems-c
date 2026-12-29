#include "successful_pairs.h"

void successful_pairs(const int *spells, int n, const int *potions, int m, long long success, int *out) {
    for (int i = 0; i < n; i++) {
        out[i] = 0;
        for (int j = 0; j < m; j++) out[i] += (long long)spells[i] * potions[j] >= success;
    }
}
