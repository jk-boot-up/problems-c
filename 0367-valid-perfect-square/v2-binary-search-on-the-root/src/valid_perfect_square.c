#include "valid_perfect_square.h"

#include <stdbool.h>

#include "util.h"

bool is_perfect_square(int num) {
    int lo = 1, hi = imin(num, 46340); /* the largest root of an int */
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2, square = mid * mid;
        if (square == num) return true;
        if (square < num) lo = mid + 1; else hi = mid - 1;
    }
    return false;
}
