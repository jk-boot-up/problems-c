#include "factorial_trailing_zeroes.h"

int trailing_zeroes(int n) {
    int fives = 0;
    for (int i = 5; i <= n; i += 5) {
        for (int x = i; x % 5 == 0; x /= 5) fives++;
    }
    return fives;
}
