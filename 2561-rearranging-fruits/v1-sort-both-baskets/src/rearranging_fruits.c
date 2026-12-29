#include "rearranging_fruits.h"

#include <stdbool.h>
#include <stdlib.h>

#include "util.h"
#include "vec.h"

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
