#include "reordered_power_of_two.h"

#include <stdbool.h>
#include <stdio.h>

static bool build(const char *digits, int size, bool *used, int placed, long long number) {
    if (placed == size) return (number & (number - 1)) == 0;
    for (int i = 0; i < size; i++) {
        if (used[i] || (placed == 0 && digits[i] == '0')) continue;
        used[i] = true;
        if (build(digits, size, used, placed + 1, 10 * number + digits[i] - '0')) return true;
        used[i] = false;
    }
    return false;
}

bool reordered_power_of_2(int n) {
    char digits[12];
    bool used[12] = {false};
    int size = snprintf(digits, sizeof digits, "%d", n);
    return build(digits, size, used, 0, 0);
}
