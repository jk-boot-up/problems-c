#include "missing_rolls.h"

#include <stdbool.h>

bool missing_rolls(const int *rolls, int m, int mean, int n, int *out) {
    int missing = mean * (n + m);
    for (int i = 0; i < m; i++) missing -= rolls[i];
    if (missing < n || missing > 6 * n) return false;
    for (int i = 0; i < n; i++) out[i] = missing / n + (i < missing % n);
    return true;
}
