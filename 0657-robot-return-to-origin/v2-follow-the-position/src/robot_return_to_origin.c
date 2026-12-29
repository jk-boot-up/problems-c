#include "robot_return_to_origin.h"

#include <stdbool.h>

bool judge_circle(const char *moves) {
    int x = 0, y = 0;
    for (; *moves; moves++) {
        switch (*moves) {
        case 'U': y++; break;
        case 'D': y--; break;
        case 'R': x++; break;
        default: x--;
        }
    }
    return x == 0 && y == 0;
}
