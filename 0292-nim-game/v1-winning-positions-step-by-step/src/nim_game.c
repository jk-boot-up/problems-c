#include "nim_game.h"

#include <stdbool.h>

bool can_win_nim(int n) {
    bool one = false, two = true, three = true; /* can the player win with one, two or three stones less? */
    for (; n > 0; n--) {
        bool wins = !one || !two || !three;
        three = two;
        two = one;
        one = wins;
    }
    return one;
}
