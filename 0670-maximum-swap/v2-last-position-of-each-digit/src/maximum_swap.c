#include "maximum_swap.h"

#include <stdio.h>
#include <stdlib.h>

int maximum_swap(int num) {
    char digits[12];
    int n = snprintf(digits, sizeof digits, "%d", num), last[10] = {0};
    for (int i = 0; i < n; i++) last[digits[i] - '0'] = i;
    for (int i = 0; i < n; i++) {
        for (int big = 9; big > digits[i] - '0'; big--) {
            if (last[big] <= i) continue;
            digits[last[big]] = digits[i];
            digits[i] = (char)('0' + big);
            return atoi(digits);
        }
    }
    return num;
}
