#include "final_prices.h"

void final_prices(const int *prices, int n, int *out) {
    for (int i = 0; i < n; i++) {
        int j = i + 1;
        while (j < n && prices[j] > prices[i]) j++;
        out[i] = j < n ? prices[i] - prices[j] : prices[i];
    }
}
