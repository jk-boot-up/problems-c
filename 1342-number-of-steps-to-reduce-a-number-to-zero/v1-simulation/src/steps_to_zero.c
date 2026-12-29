#include "steps_to_zero.h"

int number_of_steps(int num) {
    int steps = 0;
    while (num > 0) {
        num = num % 2 == 0 ? num / 2 : num - 1;
        steps++;
    }
    return steps;
}
