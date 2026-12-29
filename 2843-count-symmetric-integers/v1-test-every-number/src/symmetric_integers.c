#include "symmetric_integers.h"

int count_symmetric_integers(int low, int high) {
    int total = 0;
    for (int x = low; x <= high; x++) {
        total += x >= 10 && x < 100 && x / 10 == x % 10;
        total += x >= 1000 && x < 10000 && x / 1000 + x / 100 % 10 == x / 10 % 10 + x % 10;
    }
    return total;
}
