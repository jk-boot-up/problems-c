#include "distribute_money.h"

#include <stdbool.h>

#include "util.h"

int dist_money(int money, int children) {
    int rest = money - children;
    if (rest < 0) return -1;
    int eights = imin(rest / 7, children);
    rest -= 7 * eights;
    bool too_much = eights == children && rest > 0, four = eights == children - 1 && rest == 3;
    return too_much || four ? eights - 1 : eights;
}
