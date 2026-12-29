#include "rearranging_fruits.h"

#include <stdbool.h>
#include <stdlib.h>

#include "hash_map.h"
#include "util.h"
#include "vec.h"

long long min_cost(const int *basket1, const int *basket2, int n) {
    HashMap surplus = {0}; /* price -> count in basket 1 minus count in basket 2 */
    for (int i = 0; i < n; i++) {
        ++*map_at(&surplus, basket1[i]);
        --*map_at(&surplus, basket2[i]);
    }
    Vec prices = {0};
    long long moving = 0, cost = 0;
    bool possible = true;
    for (MapEntry *e = NULL; (e = map_next(&surplus, e));) {
        vec_push(&prices, (int)e->key);
        possible &= e->value % 2 == 0;
        moving += llabs(e->value) / 2;
    }
    sort_ints(prices.data, prices.len);
    long long swaps = moving / 2;
    for (int i = 0; i < prices.len; i++) {
        long long now = lmin(swaps, llabs(map_get(&surplus, prices.data[i], 0)) / 2);
        cost += now * lmin(prices.data[i], 2LL * prices.data[0]);
        swaps -= now;
    }
    map_free(&surplus);
    vec_free(&prices);
    return possible ? cost : -1;
}
