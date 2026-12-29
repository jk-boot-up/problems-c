#include "two_keys_keyboard.h"

int min_steps(int n) {
    int steps = 0;
    for (int d = 2; d * d <= n; d++) {
        for (; n % d == 0; n /= d) steps += d;
    }
    return n > 1 ? steps + n : steps; /* the rest is a prime number */
}
