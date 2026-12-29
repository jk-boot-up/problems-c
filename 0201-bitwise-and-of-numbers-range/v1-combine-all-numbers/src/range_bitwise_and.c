#include "range_bitwise_and.h"

int range_bitwise_and(int left, int right) {
    int out = left;
    for (long long x = left; x <= right && out != 0; x++) out &= (int)x;
    return out;
}
