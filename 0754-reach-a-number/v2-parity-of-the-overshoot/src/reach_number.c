#include "reach_number.h"

#include <math.h>
#include <stdlib.h>

int reach_number(int target) {
    long long distance = abs(target);
    long long k = (long long)ceil((sqrt(8.0 * (double)distance + 1) - 1) / 2);
    while ((k * (k + 1) / 2 - distance) % 2 != 0) k++;
    return (int)k;
}
