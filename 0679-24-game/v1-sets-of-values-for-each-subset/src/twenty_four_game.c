#include "twenty_four_game.h"

#include <stdbool.h>
#include <stdlib.h>

#include "hash_map.h"

/* The fraction p / q in lowest terms, as one number. */
static long long pack(long long p, long long q) {
    long long a = p, b = q;
    while (b != 0) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return p / a * (1 << 20) + q / a;
}

/* Adds all results of x and y to the set. */
static void combine(long long x, long long y, HashMap *out) {
    long long p = x >> 20, q = x & 0xfffff, r = y >> 20, s = y & 0xfffff;
    map_add(out, pack(p * s + r * q, q * s));
    map_add(out, pack(llabs(p * s - r * q), q * s));
    map_add(out, pack(p * r, q * s));
    if (r != 0) map_add(out, pack(p * s, q * r));
}

bool judge_point24(const int cards[4]) {
    HashMap values[16] = {{0}}; /* all results for each set of cards */
    for (int i = 0; i < 4; i++) map_add(&values[1 << i], pack(cards[i], 1));
    for (int set = 1; set < 16; set++) {
        for (int a = (set - 1) & set; a > 0; a = (a - 1) & set) {
            for (MapEntry *x = NULL; (x = map_next(&values[a], x));) {
                for (MapEntry *y = NULL; (y = map_next(&values[set ^ a], y));) combine(x->key, y->key, &values[set]);
            }
        }
    }
    bool possible = map_has(&values[15], pack(24, 1));
    for (int set = 0; set < 16; set++) map_free(&values[set]);
    return possible;
}
