#include "last_stone_weight.h"

#include <stdlib.h>

#include "util.h"

int last_stone_weight(const int *stones, int n) {
    int *list = copy_ints(stones, n);
    while (n > 1) {
        sort_ints(list, n);
        int rest = list[n - 1] - list[n - 2];
        n -= 2;
        if (rest > 0) list[n++] = rest;
    }
    int last = n == 0 ? 0 : list[0];
    free(list);
    return last;
}
