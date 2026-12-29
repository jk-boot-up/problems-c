#include "nim_game.h"

#include <stdbool.h>

bool can_win_nim(int n) {
    return n % 4 != 0;
}
