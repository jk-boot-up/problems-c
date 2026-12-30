#include "can_i_win.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

typedef enum { UNKNOWN, WON, LOST } Result;

static bool wins(Result *memo, int used, int max, int missing) {
    if (memo[used] != UNKNOWN) return memo[used] == WON;
    bool win = false;
    for (int x = max; x > 0 && !win; x--) {
        int bit = 1 << (x - 1);
        if ((used & bit) == 0) win = x >= missing || !wins(memo, used | bit, max, missing - x);
    }
    memo[used] = win ? WON : LOST;
    return win;
}

bool can_i_win(int max_choosable, int desired_total) {
    if (desired_total <= 0) return true;
    if (max_choosable * (max_choosable + 1) / 2 < desired_total) return false;
    Result *memo = xcalloc((size_t)1 << max_choosable, sizeof *memo); /* for each set of used numbers */
    bool win = wins(memo, 0, max_choosable, desired_total);
    free(memo);
    return win;
}
