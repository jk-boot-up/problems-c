#include "complement_of_base10.h"

int bitwise_complement(int n) {
    int mask = 1;
    while (mask < n) mask = mask << 1 | 1;
    return n ^ mask;
}
