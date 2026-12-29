#include "reach_number.h"

#include <stdlib.h>

int reach_number(int target) {
    int distance = abs(target), sum = 0, k = 0;
    while (sum < distance || (sum - distance) % 2 != 0) sum += ++k;
    return k;
}
