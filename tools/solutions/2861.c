//// h
/*
 * Machine i needs composition[i][j] units of metal j for one alloy. There are stock[j] units, and more cost cost[j] each.
 * Returns the most alloys that one of the k machines can make within the budget.
 */
int max_number_of_alloys(int n, int k, int budget, int composition[k][n], const int *stock, const int *cost);
//// v1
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
//// v2
int max_number_of_alloys(int n, int k, int budget, int composition[k][n], const int *stock, const int *cost) {
    int best = 0;
    for (int m = 0; m < k; m++) {
        int lo = best, hi = stock[0] + budget;
        while (lo < hi) {
            int alloys = lo + (hi - lo + 1) / 2;
            long long price = 0;
            for (int j = 0; j < n && price <= budget; j++) {
                price += lmax(0, (long long)alloys * composition[m][j] - stock[j]) * cost[j];
            }
            if (price <= budget) lo = alloys; else hi = alloys - 1;
        }
        best = lo;
    }
    return best;
}
//// test
TEST(examples) {
    int one[][3] = {{1, 1, 1}, {1, 1, 10}}, two[][2] = {{2, 1}, {1, 2}, {1, 1}}, three[][1] = {{1}};
    CHECK_INT(2, max_number_of_alloys(3, 2, 15, one, (int[]){0, 0, 0}, (int[]){1, 2, 3}));
    CHECK_INT(5, max_number_of_alloys(3, 2, 15, one, (int[]){0, 0, 100}, (int[]){1, 2, 3}));
    CHECK_INT(2, max_number_of_alloys(2, 3, 10, two, (int[]){1, 1}, (int[]){5, 5}));
    CHECK_INT(0, max_number_of_alloys(1, 1, 0, three, (int[]){0}, (int[]){1}));
}
