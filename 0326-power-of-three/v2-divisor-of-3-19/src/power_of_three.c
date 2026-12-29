#include "power_of_three.h"

#include <stdbool.h>

bool is_power_of_three(int n) {
    return n > 0 && 1162261467 % n == 0; /* 3^19, the largest power of three that fits */
}
