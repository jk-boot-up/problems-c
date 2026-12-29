#include "rotate_function.h"

#include <limits.h>

#include "util.h"

int max_rotate_function(const int *nums, int n) {
    int best = INT_MIN;
    for (int k = 0; k < n; k++) {
        int f = 0;
        for (int i = 0; i < n; i++) f += i * nums[(i - k + n) % n];
        best = imax(best, f);
    }
    return best;
}
