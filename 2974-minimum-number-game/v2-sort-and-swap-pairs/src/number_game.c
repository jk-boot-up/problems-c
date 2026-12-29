#include "number_game.h"

#include <stdlib.h>
#include <string.h>

#include "util.h"

void number_game(const int *nums, int n, int *out) {
    memcpy(out, nums, (size_t)n * sizeof *out);
    sort_ints(out, n);
    for (int i = 0; i < n; i += 2) swap_int(&out[i], &out[i + 1]);
}
