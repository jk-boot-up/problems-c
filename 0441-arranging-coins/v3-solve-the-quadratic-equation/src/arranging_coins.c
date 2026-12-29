#include "arranging_coins.h"

#include <math.h>

int arrange_coins(int n) {
    return (int)((sqrt(8.0 * n + 1) - 1) / 2);
}
