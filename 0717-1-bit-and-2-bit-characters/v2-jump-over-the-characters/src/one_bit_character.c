#include "one_bit_character.h"

#include <stdbool.h>

bool is_one_bit_character(const int *bits, int n) {
    int i = 0;
    while (i < n - 1) i += bits[i] + 1;
    return i == n - 1;
}
