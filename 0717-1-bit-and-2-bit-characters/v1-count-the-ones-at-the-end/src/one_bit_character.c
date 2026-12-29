#include "one_bit_character.h"

#include <stdbool.h>

bool is_one_bit_character(const int *bits, int n) {
    int i = n - 2;
    while (i >= 0 && bits[i] == 1) i--;
    return (n - i) % 2 == 0;
}
