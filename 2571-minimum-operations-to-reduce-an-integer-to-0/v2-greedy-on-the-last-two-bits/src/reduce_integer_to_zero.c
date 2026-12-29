#include "reduce_integer_to_zero.h"

int min_operations(int n) {
    int operations = 0;
    while (n > 0) {
        if (n % 2 == 0) {
            n /= 2;
            continue;
        }
        n += n % 4 == 3 ? 1 : -1;
        operations++;
    }
    return operations;
}
