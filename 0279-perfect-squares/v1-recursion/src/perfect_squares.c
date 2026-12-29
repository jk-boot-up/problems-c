#include "perfect_squares.h"

#include "util.h"

int num_squares(int n) {
    int best = n; /* n times 1 */
    for (int s = 1; s * s <= n; s++) best = imin(best, 1 + num_squares(n - s * s));
    return best;
}
