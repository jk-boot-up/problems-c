#include "balanced_number.h"

#include <stdbool.h>

static bool is_balanced(int x) {
    int count[10] = {0};
    for (; x > 0; x /= 10) count[x % 10]++;
    if (count[0] > 0) return false;
    for (int d = 1; d < 10; d++) {
        if (count[d] > 0 && count[d] != d) return false;
    }
    return true;
}

int next_beautiful_number(int n) {
    int x = n + 1;
    while (!is_balanced(x)) x++;
    return x;
}
