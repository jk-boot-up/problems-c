#include "maximum_swap.h"

#include <stdio.h>
#include <stdlib.h>

#include "util.h"

static void swap(char *a, char *b) {
    char t = *a;
    *a = *b;
    *b = t;
}

int maximum_swap(int num) {
    char digits[12];
    int n = snprintf(digits, sizeof digits, "%d", num), best = num;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            swap(&digits[i], &digits[j]);
            best = imax(best, atoi(digits));
            swap(&digits[i], &digits[j]);
        }
    }
    return best;
}
