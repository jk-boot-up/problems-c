#include "rand10_from_rand7.h"

int rand10(int (*rand7)(void)) {
    int coin, five;
    do coin = rand7(); while (coin == 7);
    do five = rand7(); while (five > 5);
    return coin % 2 == 0 ? five + 5 : five;
}
