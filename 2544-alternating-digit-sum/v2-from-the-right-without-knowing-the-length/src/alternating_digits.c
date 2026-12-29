#include "alternating_digits.h"

int alternate_digit_sum(int n) {
    int sum = 0;
    for (; n > 0; n /= 10) sum = n % 10 - sum;
    return sum;
}
