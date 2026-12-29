#include "move_all_balls.h"

#include <string.h>

void min_operations(const char *boxes, int *out) {
    int n = (int)strlen(boxes);
    for (int i = 0, balls = 0, cost = 0; i < n; i++) {
        out[i] = cost;
        balls += boxes[i] - '0';
        cost += balls;
    }
    for (int i = n - 1, balls = 0, cost = 0; i >= 0; i--) {
        out[i] += cost;
        balls += boxes[i] - '0';
        cost += balls;
    }
}
