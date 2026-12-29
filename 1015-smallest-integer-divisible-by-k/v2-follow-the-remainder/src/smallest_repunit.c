#include "smallest_repunit.h"

int smallest_repunit_div_by_k(int k) {
    if (k % 2 == 0 || k % 5 == 0) return -1;
    int remainder = 1 % k, length = 1;
    for (; remainder != 0; length++) remainder = (10 * remainder + 1) % k;
    return length;
}
