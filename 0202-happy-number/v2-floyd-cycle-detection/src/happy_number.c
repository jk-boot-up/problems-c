#include "happy_number.h"

#include <stdbool.h>

static int next(int x) {
    int sum = 0;
    for (; x > 0; x /= 10) {
        int d = x % 10;
        sum += d * d;
    }
    return sum;
}

bool is_happy(int n) {
    int slow = n, fast = next(n);
    while (fast != 1 && slow != fast) {
        slow = next(slow);
        fast = next(next(fast));
    }
    return fast == 1;
}
