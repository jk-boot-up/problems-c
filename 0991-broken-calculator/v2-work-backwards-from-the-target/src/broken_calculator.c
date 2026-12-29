#include "broken_calculator.h"

int broken_calc(int start_value, int target) {
    int operations = 0;
    for (; target > start_value; operations++) target = target % 2 == 0 ? target / 2 : target + 1;
    return operations + start_value - target;
}
