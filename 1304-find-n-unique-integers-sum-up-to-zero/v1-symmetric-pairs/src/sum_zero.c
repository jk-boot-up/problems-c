#include "sum_zero.h"

void sum_zero(int n, int *out) {
    int i = 0;
    for (int k = 1; k <= n / 2; k++) {
        out[i++] = k;
        out[i++] = -k;
    }
    if (n % 2 == 1) out[i] = 0;
}
