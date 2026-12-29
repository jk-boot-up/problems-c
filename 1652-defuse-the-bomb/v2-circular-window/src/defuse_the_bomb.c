#include "defuse_the_bomb.h"

#include <stdlib.h>

void decrypt(const int *code, int n, int k, int *out) {
    int from = k > 0 ? 1 : n + k, size = abs(k), sum = 0; /* the window for number 0 */
    for (int i = 0; i < size; i++) sum += code[(from + i) % n];
    for (int i = 0; i < n; i++) {
        out[i] = sum;
        sum += code[(from + size + i) % n] - code[(from + i) % n];
    }
}
