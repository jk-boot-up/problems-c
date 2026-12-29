#include "valid_perfect_square.h"

#include <stdbool.h>

bool is_perfect_square(int num) {
    for (int odd = 1; num > 0; odd += 2) num -= odd;
    return num == 0;
}
