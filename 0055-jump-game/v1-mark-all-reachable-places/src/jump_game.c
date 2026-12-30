#include "jump_game.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

bool can_jump(const int *nums, int n) {
    bool *reachable = xcalloc((size_t)n, sizeof *reachable);
    reachable[0] = true;
    for (int i = 0; i < n; i++) {
        if (!reachable[i]) continue;
        for (int j = i + 1; j < n && j <= i + nums[i]; j++) reachable[j] = true;
    }
    bool last = reachable[n - 1];
    free(reachable);
    return last;
}
