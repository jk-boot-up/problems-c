#include "richest_customer_wealth.h"

#include "util.h"

int maximum_wealth(int m, int n, int accounts[m][n]) {
    int best = 0;
    for (int customer = 0; customer < m; customer++) {
        int sum = 0;
        for (int bank = 0; bank < n; bank++) sum += accounts[customer][bank];
        best = imax(best, sum);
    }
    return best;
}
