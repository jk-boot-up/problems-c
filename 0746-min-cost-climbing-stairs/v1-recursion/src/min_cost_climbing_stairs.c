#include "min_cost_climbing_stairs.h"

#include "util.h"

static int reach(const int *cost, int step) {
    if (step < 2) return 0;
    return imin(reach(cost, step - 1) + cost[step - 1], reach(cost, step - 2) + cost[step - 2]);
}

int min_cost_climbing_stairs(const int *cost, int n) {
    return reach(cost, n);
}
