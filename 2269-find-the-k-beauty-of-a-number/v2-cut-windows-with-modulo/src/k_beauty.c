#include "k_beauty.h"

#include <stdbool.h>

int divisor_substrings(int num, int k) {
    long long size = 1, rest = num;
    while (k-- > 0) size *= 10;
    int beauty = 0;
    while (true) {
        long long part = rest % size;
        beauty += part > 0 && num % part == 0;
        if (rest < size) return beauty;
        rest /= 10;
    }
}
