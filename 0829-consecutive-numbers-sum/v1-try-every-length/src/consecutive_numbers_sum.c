#include "consecutive_numbers_sum.h"

int consecutive_numbers_sum(int n) {
    int ways = 0;
    for (int k = 1, rest = n; rest > 0; rest -= k++) ways += rest % k == 0;
    return ways;
}
