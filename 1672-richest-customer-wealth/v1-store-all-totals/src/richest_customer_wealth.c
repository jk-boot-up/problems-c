#include "richest_customer_wealth.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int maximum_wealth(int m, int n, int accounts[m][n]) {
    int *wealth = xcalloc((size_t)m, sizeof *wealth), best = 0;
    for (int bank = 0; bank < n; bank++) {
        for (int customer = 0; customer < m; customer++) wealth[customer] += accounts[customer][bank];
    }
    for (int customer = 0; customer < m; customer++) best = imax(best, wealth[customer]);
    free(wealth);
    return best;
}
