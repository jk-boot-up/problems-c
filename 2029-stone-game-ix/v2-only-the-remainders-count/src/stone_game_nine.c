#include "stone_game_nine.h"

#include <stdbool.h>
#include <stdlib.h>

bool stone_game_ix(const int *stones, int n) {
    int count[3] = {0};
    for (int i = 0; i < n; i++) count[stones[i] % 3]++;
    if (count[0] % 2 == 0) return count[1] > 0 && count[2] > 0;
    return abs(count[1] - count[2]) > 2;
}
