#include "jump_game.h"

#include <stdbool.h>

#include "util.h"

bool can_jump(const int *nums, int n) {
    int reach = 0;
    for (int i = 0; i < n; i++) {
        if (i > reach) {
            return false;
        }
        reach = imax(reach, i + nums[i]);
        if (reach >= n - 1) {
            return true;
        }
    }
    return true;
}
