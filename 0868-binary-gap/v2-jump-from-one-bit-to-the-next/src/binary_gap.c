#include "binary_gap.h"

#include "util.h"

int binary_gap(int n) {
    int best = 0, last = __builtin_ctz((unsigned)n); /* the number of zeros behind the last 1 */
    for (n &= n - 1; n != 0; n &= n - 1) {
        int at = __builtin_ctz((unsigned)n);
        best = imax(best, at - last);
        last = at;
    }
    return best;
}
