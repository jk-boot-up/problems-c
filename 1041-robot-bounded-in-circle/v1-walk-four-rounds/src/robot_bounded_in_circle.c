#include "robot_bounded_in_circle.h"

#include <stdbool.h>

bool is_robot_bounded(const char *instructions) {
    static const int DIRS[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
    int x = 0, y = 0, d = 0;
    for (int round = 0; round < 4; round++) {
        for (const char *c = instructions; *c; c++) {
            if (*c == 'L') d = (d + 3) % 4;
            if (*c == 'R') d = (d + 1) % 4;
            if (*c != 'G') continue;
            x += DIRS[d][0];
            y += DIRS[d][1];
        }
    }
    return x == 0 && y == 0;
}
