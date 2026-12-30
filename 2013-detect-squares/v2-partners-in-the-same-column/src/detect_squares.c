#include "detect_squares.h"

#include <stdlib.h>

#include "alloc.h"

enum { SIZE = 1001 };

struct DetectSquares {
    int at[SIZE][SIZE]; /* how often each point was added */
};

DetectSquares *detect_squares_create(void) { return xcalloc(1, sizeof(DetectSquares)); }

void detect_squares_add(DetectSquares *d, const int point[2]) { d->at[point[0]][point[1]]++; }

int detect_squares_count(const DetectSquares *d, const int point[2]) {
    int x = point[0], y = point[1], total = 0;
    for (int y2 = 0; y2 < SIZE; y2++) {
        int side = abs(y2 - y);
        if (side == 0 || d->at[x][y2] == 0) continue;
        if (x >= side) total += d->at[x][y2] * d->at[x - side][y] * d->at[x - side][y2];
        if (x + side < SIZE) total += d->at[x][y2] * d->at[x + side][y] * d->at[x + side][y2];
    }
    return total;
}

void detect_squares_free(DetectSquares *d) { free(d); }
