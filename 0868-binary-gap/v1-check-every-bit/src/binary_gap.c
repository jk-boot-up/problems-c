#include "binary_gap.h"

#include "util.h"

int binary_gap(int n) {
    int best = 0, last = -1;
    for (int at = 0; at < 31; at++) {
        if ((n >> at & 1) == 0) continue;
        if (last >= 0) best = imax(best, at - last);
        last = at;
    }
    return best;
}
