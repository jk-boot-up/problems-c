#include "digits_that_divide.h"

int count_digits(int num) {
    int count = 0;
    for (int rest = num; rest > 0; rest /= 10) count += num % (rest % 10) == 0;
    return count;
}
