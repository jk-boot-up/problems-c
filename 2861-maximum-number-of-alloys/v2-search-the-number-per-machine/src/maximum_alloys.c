#include "maximum_alloys.h"

#include "util.h"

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
