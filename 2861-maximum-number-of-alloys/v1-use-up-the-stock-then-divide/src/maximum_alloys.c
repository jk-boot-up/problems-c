#include "maximum_alloys.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

typedef struct {
    long long lasts;    /* number of alloys for which the stock is enough */
    long long rate;     /* price per alloy after that */
    long long in_stock; /* value of the stock */
} Metal;

static int by_lasts(const void *a, const void *b) { return cmp_ll(&((const Metal *)a)->lasts, &((const Metal *)b)->lasts); }

int max_number_of_alloys(int n, int k, int budget, int composition[k][n], const int *stock, const int *cost) {
    Metal *metals = xmalloc((size_t)n * sizeof *metals);
    long long best = 0;
    for (int m = 0; m < k; m++) {
        for (int j = 0; j < n; j++) {
            int need = composition[m][j];
            metals[j] = (Metal){stock[j] / need, (long long)need * cost[j], (long long)stock[j] * cost[j]};
        }
        qsort(metals, (size_t)n, sizeof *metals, by_lasts);
        long long rate = 0, fixed = 0, reachable = 0; /* price of x alloys: rate * x - fixed */
        for (int i = 0; i < n; i++) {
            rate += metals[i].rate;
            fixed += metals[i].in_stock;
            long long x = (budget + fixed) / rate, runs_out = i + 1 < n ? metals[i + 1].lasts : LLONG_MAX;
            reachable = lmax(metals[i].lasts, lmin(x, runs_out));
            if (x <= runs_out) break;
        }
        best = lmax(best, reachable);
    }
    free(metals);
    return (int)best;
}
