#include "digits_that_divide.h"

int count_digits(int num) {
    int times[10] = {0}, count = 0;
    for (int rest = num; rest > 0; rest /= 10) times[rest % 10]++;
    for (int d = 1; d < 10; d++) {
        if (times[d] > 0 && num % d == 0) count += times[d];
    }
    return count;
}
