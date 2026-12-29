#include "reaching_points.h"

#include <stdbool.h>

bool reaching_points(int sx, int sy, int tx, int ty) {
    while (tx >= sx && ty >= sy) {
        if (tx == sx && ty == sy) return true;
        if (tx > ty) tx -= ty; else ty -= tx;
    }
    return false;
}
