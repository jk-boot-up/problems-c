#include "min_increments_on_subarrays.h"

#include "util.h"

int min_number_operations(const int *target, int n) {
    int operations = target[0];
    for (int i = 1; i < n; i++) operations += imax(0, target[i] - target[i - 1]);
    return operations;
}
