#include "days_for_bouquets.h"

#include <stdlib.h>

#include "util.h"

static int bouquets(const int *bloom_day, int n, int day, int k) {
    int made = 0, row = 0;
    for (int i = 0; i < n; i++) {
        row = bloom_day[i] <= day ? row + 1 : 0;
        if (row < k) continue;
        made++;
        row = 0;
    }
    return made;
}

int min_days(const int *bloom_day, int n, int m, int k) {
    int *days = copy_ints(bloom_day, n), result = -1;
    sort_ints(days, n);
    for (int i = 0; i < n && result < 0; i++) {
        if (bouquets(bloom_day, n, days[i], k) >= m) result = days[i];
    }
    free(days);
    return result;
}
