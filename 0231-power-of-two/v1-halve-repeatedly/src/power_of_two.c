#include "power_of_two.h"

#include <stdbool.h>

bool is_power_of_two(int n) {
    if (n <= 0) return false;
    while (n % 2 == 0) n /= 2;
    return n == 1;
}
