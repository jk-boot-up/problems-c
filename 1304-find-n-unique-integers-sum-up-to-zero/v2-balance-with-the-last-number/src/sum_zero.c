#include "sum_zero.h"

void sum_zero(int n, int *out) {
    out[n - 1] = 0;
    for (int i = 1; i < n; i++) {
        out[i - 1] = i;
        out[n - 1] -= i;
    }
}
