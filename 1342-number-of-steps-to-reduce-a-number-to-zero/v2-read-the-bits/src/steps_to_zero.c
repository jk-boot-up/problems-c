#include "steps_to_zero.h"

int number_of_steps(int num) {
    if (num == 0) return 0;
    int ones = 0, length = 0;
    for (; num > 0; num >>= 1) {
        ones += num & 1;
        length++;
    }
    return ones + length - 1;
}
