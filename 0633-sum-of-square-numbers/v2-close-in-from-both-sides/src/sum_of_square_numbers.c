#include "sum_of_square_numbers.h"

#include <math.h>
#include <stdbool.h>

bool judge_square_sum(int c) {
    long long a = 0, b = (long long)sqrt(c);
    while (a <= b) {
        long long sum = a * a + b * b;
        if (sum == c) return true;
        if (sum < c) a++; else b--;
    }
    return false;
}
