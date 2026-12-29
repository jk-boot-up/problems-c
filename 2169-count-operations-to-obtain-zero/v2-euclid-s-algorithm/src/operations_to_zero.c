#include "operations_to_zero.h"

int count_operations(int num1, int num2) {
    int operations = 0;
    while (num1 > 0 && num2 > 0) {
        operations += num1 / num2;
        int rest = num1 % num2;
        num1 = num2;
        num2 = rest;
    }
    return operations;
}
