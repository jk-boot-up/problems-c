#include "robot_bounded_in_circle.h"

#include <stdbool.h>

bool is_robot_bounded(const char *instructions) {
    int x = 0, y = 0, dx = 0, dy = 1;
    for (const char *c = instructions; *c; c++) {
        if (*c == 'G') {
            x += dx;
            y += dy;
        } else {
            int turn = *c == 'L' ? 1 : -1, old = dx;
            dx = -dy * turn;
            dy = old * turn;
        }
    }
    return (x == 0 && y == 0) || dy != 1; /* back at the start, or with another direction */
}
