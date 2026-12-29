#include "guess_number.h"

#include <stdbool.h>

int guess_number(int n, Guess guess) {
    int lo = 1, hi = n;
    while (true) {
        int mid = lo + (hi - lo) / 2, answer = guess(mid);
        if (answer == 0) return mid;
        if (answer < 0) hi = mid - 1; else lo = mid + 1;
    }
}
