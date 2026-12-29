#include "hand_of_straights.h"

#include <stdbool.h>
#include <stdlib.h>

#include "hash_map.h"
#include "util.h"

bool is_n_straight_hand(const int *hand, int n, int group_size) {
    if (n % group_size != 0) return false;
    HashMap count = {0};
    for (int i = 0; i < n; i++) ++*map_at(&count, hand[i]);
    int *values = copy_ints(hand, n);
    sort_ints(values, n);
    bool ok = true;
    for (int i = 0; i < n && ok; i++) {
        long long c = map_get(&count, values[i], 0); /* so many groups begin with this value */
        if (c == 0) continue;
        for (int x = values[i]; x < values[i] + group_size && ok; x++) {
            long long have = map_get(&count, x, 0);
            ok = have >= c;
            map_put(&count, x, have - c);
        }
    }
    free(values);
    map_free(&count);
    return ok;
}
