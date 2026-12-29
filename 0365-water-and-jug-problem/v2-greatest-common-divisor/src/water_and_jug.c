#include "water_and_jug.h"

#include <stdbool.h>

bool can_measure_water(int x, int y, int target) {
    if (target > x + y) return false;
    int a = x, b = y;
    while (b != 0) {
        int t = a % b;
        a = b;
        b = t;
    }
    return target % a == 0;
}
