#include "range_bitwise_and.h"

int range_bitwise_and(int left, int right) {
    while (right > left) right &= right - 1; /* removes the lowest 1 */
    return right;
}
