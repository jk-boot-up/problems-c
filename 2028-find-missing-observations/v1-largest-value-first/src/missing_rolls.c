#include "missing_rolls.h"

#include <stdbool.h>

#include "util.h"

bool missing_rolls(const int *rolls, int m, int mean, int n, int *out) {
    int missing = mean * (n + m);
    for (int i = 0; i < m; i++) missing -= rolls[i];
    for (int i = 0; i < n; i++) {
        out[i] = imin(6, missing - (n - 1 - i));
        if (out[i] < 1) return false;
        missing -= out[i];
    }
    return missing == 0;
}
