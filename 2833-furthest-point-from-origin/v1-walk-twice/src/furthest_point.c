#include "furthest_point.h"

#include <stdlib.h>

#include "util.h"

/* Returns the distance if each '_' is this step. */
static int walk(const char *moves, int blank) {
    int position = 0;
    for (; *moves; moves++) position += *moves == 'R' ? 1 : *moves == 'L' ? -1 : blank;
    return abs(position);
}

int furthest_distance_from_origin(const char *moves) { return imax(walk(moves, 1), walk(moves, -1)); }
