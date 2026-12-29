#include "rand10_from_rand7.h"

int rand10(int (*rand7)(void)) {
    int x;
    do {
        x = 7 * (rand7() - 1);
        x += rand7();
    } while (x > 40);
    return x % 10 + 1;
}
