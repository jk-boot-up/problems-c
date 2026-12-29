#include "defuse_the_bomb.h"

#include <stdlib.h>

void decrypt(const int *code, int n, int k, int *out) {
    int step = (k > 0) - (k < 0);
    for (int i = 0; i < n; i++) {
        out[i] = 0;
        for (int j = 1; j <= abs(k); j++) out[i] += code[(i + j * step + n) % n];
    }
}
