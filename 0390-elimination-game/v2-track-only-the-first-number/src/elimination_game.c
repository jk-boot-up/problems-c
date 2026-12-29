#include "elimination_game.h"

#include <stdbool.h>

int last_remaining(int n) {
    int first = 1, step = 1;
    bool from_left = true;
    for (int count = n; count > 1; count /= 2) {
        if (from_left || count % 2 == 1) first += step;
        step *= 2;
        from_left = !from_left;
    }
    return first;
}
