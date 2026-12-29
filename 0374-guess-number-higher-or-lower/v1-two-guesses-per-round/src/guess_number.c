#include "guess_number.h"

#include <stdbool.h>

int guess_number(int n, Guess guess) {
    int low = 1, high = n;
    while (true) {
        int third = (high - low) / 3, a = low + third, b = high - third;
        int first = guess(a), second = guess(b);
        if (first == 0) return a;
        if (second == 0) return b;
        if (first < 0) {
            high = a - 1;
        } else if (second > 0) {
            low = b + 1;
        } else {
            low = a + 1;
            high = b - 1;
        }
    }
}
