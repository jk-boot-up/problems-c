#include "operations_to_zero.h"

int count_operations(int num1, int num2) {
    int operations = 0;
    for (; num1 > 0 && num2 > 0; operations++) {
        if (num1 >= num2) num1 -= num2; else num2 -= num1;
    }
    return operations;
}
