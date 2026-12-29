#include "twenty_four_game.h"

#include <math.h>
#include <stdbool.h>

static bool solve(const double *a, int n) {
    if (n == 1) return fabs(a[0] - 24) < 1e-6;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            double x = a[i], y = a[j], results[6] = {x + y, x - y, y - x, x * y}, next[3];
            int count = 4, size = 0;
            if (y != 0) results[count++] = x / y;
            if (x != 0) results[count++] = y / x;
            for (int k = 0; k < n; k++) {
                if (k != i && k != j) next[size++] = a[k];
            }
            for (int k = 0; k < count; k++) {
                next[size] = results[k];
                if (solve(next, size + 1)) return true;
            }
        }
    }
    return false;
}

bool judge_point24(const int cards[4]) {
    return solve((double[]){cards[0], cards[1], cards[2], cards[3]}, 4);
}
