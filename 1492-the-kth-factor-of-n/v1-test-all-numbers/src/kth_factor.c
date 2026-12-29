#include "kth_factor.h"

int kth_factor(int n, int k) {
    for (int d = 1; d <= n; d++) {
        if (n % d == 0 && --k == 0) return d;
    }
    return -1;
}
