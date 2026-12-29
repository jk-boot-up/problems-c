#include "move_all_balls.h"

#include <stdlib.h>

void min_operations(const char *boxes, int *out) {
    for (int i = 0; boxes[i]; i++) {
        out[i] = 0;
        for (int j = 0; boxes[j]; j++) out[i] += boxes[j] == '1' ? abs(i - j) : 0;
    }
}
