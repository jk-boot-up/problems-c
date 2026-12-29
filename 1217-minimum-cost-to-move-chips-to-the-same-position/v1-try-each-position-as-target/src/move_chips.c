#include "move_chips.h"

#include <stdlib.h>

#include "util.h"

int min_cost_to_move_chips(const int *position, int n) {
    int best = n;
    for (int i = 0; i < n; i++) {
        int cost = 0;
        for (int j = 0; j < n; j++) cost += abs(position[j] - position[i]) % 2;
        best = imin(best, cost);
    }
    return best;
}
