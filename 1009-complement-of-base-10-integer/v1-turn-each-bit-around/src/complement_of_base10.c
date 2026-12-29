#include "complement_of_base10.h"

int bitwise_complement(int n) {
    int out = 0, place = 1;
    do {
        if (n % 2 == 0) out += place;
        n /= 2;
        place *= 2;
    } while (n > 0);
    return out;
}
