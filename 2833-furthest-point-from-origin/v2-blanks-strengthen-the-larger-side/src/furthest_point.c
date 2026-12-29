#include "furthest_point.h"

#include <stdlib.h>

int furthest_distance_from_origin(const char *moves) {
    int position = 0, blanks = 0;
    for (; *moves; moves++) {
        if (*moves == 'R') position++;
        else if (*moves == 'L') position--;
        else blanks++;
    }
    return abs(position) + blanks;
}
