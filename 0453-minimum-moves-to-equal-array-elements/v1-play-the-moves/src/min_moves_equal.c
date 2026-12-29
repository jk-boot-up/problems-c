#include "min_moves_equal.h"

#include <stdbool.h>
#include <stdlib.h>

#include "util.h"

int min_moves(const int *nums, int n) {
    int *a = copy_ints(nums, n), moves = 0;
    while (true) {
        int max = 0;
        bool equal = true;
        for (int i = 1; i < n; i++) {
            equal &= a[i] == a[0];
            if (a[i] > a[max]) max = i;
        }
        if (equal) break;
        for (int i = 0; i < n; i++) a[i] += i != max;
        moves++;
    }
    free(a);
    return moves;
}
