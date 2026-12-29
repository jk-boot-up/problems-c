#include "power_of_four.h"

#include <stdbool.h>

bool is_power_of_four(int n) {
    return n > 0 && (n & (n - 1)) == 0 && (n & 0x55555555) != 0;
}
