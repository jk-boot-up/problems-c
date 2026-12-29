#include "can_i_win.h"

#include <stdbool.h>

/* Returns whether the player whose turn it is wins if this much is missing. */
static bool wins(bool *used, int max, int missing) {
    for (int x = max; x > 0; x--) {
        if (used[x]) continue;
        if (x >= missing) return true;
        used[x] = true;
        bool win = !wins(used, max, missing - x);
        used[x] = false;
        if (win) return true;
    }
    return false;
}

bool can_i_win(int max_choosable, int desired_total) {
    bool used[21] = {false};
    if (desired_total <= 0) return true;
    return max_choosable * (max_choosable + 1) / 2 >= desired_total && wins(used, max_choosable, desired_total);
}
