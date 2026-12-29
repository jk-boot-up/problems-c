#include "flip_three_to_ones.h"

#include <stdbool.h>
#include <stdlib.h>

#include "util.h"

int min_operations(const int *nums, int n) {
    int *copy = copy_ints(nums, n), operations = 0;
    for (int i = 0; i + 2 < n; i++) {
        if (copy[i] == 1) continue;
        for (int j = i; j < i + 3; j++) copy[j] ^= 1;
        operations++;
    }
    bool possible = copy[n - 2] == 1 && copy[n - 1] == 1;
    free(copy);
    return possible ? operations : -1;
}
