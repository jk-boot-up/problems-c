#include "move_chips.h"

#include "util.h"

int min_cost_to_move_chips(const int *position, int n) {
    int odd = 0;
    for (int i = 0; i < n; i++) odd += position[i] % 2;
    return imin(odd, n - odd);
}
