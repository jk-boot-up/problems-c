#include "perfect_squares.h"

#include <math.h>
#include <stdbool.h>

static bool is_square(int x) {
    int root = (int)sqrt(x);
    return root * root == x;
}

int num_squares(int n) {
    if (is_square(n)) return 1;
    int rest = n;
    while (rest % 4 == 0) rest /= 4;
    if (rest % 8 == 7) return 4;
    for (int s = 1; s * s <= n; s++) {
        if (is_square(n - s * s)) return 2;
    }
    return 3;
}
