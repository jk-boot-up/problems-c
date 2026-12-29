//// h
/*
 * Two baskets hold n fruits each. Swapping one fruit of each costs the smaller of their prices. Returns the lowest cost to
 * make both baskets equal, or -1.
 */
long long min_cost(const int *basket1, const int *basket2, int n);
//// v1
/* Moves every second one of the prices that only one basket has to its list; returns false if one has no partner. */
static bool take_pair(const int *sorted, int n, int *at, Vec *surplus) {
    if (*at + 1 == n || sorted[*at + 1] != sorted[*at]) return false;
    vec_push(surplus, sorted[*at]);
    *at += 2;
    return true;
}

long long min_cost(const int *basket1, const int *basket2, int n) {
    int *a = copy_ints(basket1, n), *b = copy_ints(basket2, n), i = 0, j = 0;
    sort_ints(a, n);
    sort_ints(b, n);
    Vec from_a = {0}, from_b = {0};
    bool possible = true;
    while (possible && (i < n || j < n)) {
        if (i < n && j < n && a[i] == b[j]) {
            i++;
            j++;
        } else if (j == n || (i < n && a[i] < b[j])) {
            possible = take_pair(a, n, &i, &from_a);
        } else {
            possible = take_pair(b, n, &j, &from_b);
        }
    }
    long long cost = 0, helper = 2LL * imin(a[0], b[0]);
    for (int k = 0; possible && k < from_a.len; k++) {
        cost += lmin(helper, imin(from_a.data[k], from_b.data[from_a.len - 1 - k]));
    }
    free(a);
    free(b);
    vec_free(&from_a);
    vec_free(&from_b);
    return possible ? cost : -1;
}
//// v2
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
//// sub
the sorted map. => sorting the different prices.
//// test
TEST(examples) {
    CHECK_INT(1, min_cost((int[]){4, 2, 2, 2}, (int[]){1, 4, 1, 2}, 4));
    CHECK_INT(-1, min_cost((int[]){2, 3, 4, 1}, (int[]){3, 2, 5, 1}, 4));
    CHECK_INT(0, min_cost((int[]){5}, (int[]){5}, 1));
    CHECK_INT(4, min_cost((int[]){1, 1, 8, 8, 9, 9}, (int[]){1, 1, 7, 7, 6, 6}, 6));
}
