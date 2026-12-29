#include "good_meals.h"

#include "hash_map.h"

int count_pairs(const int *deliciousness, int n) {
    HashMap seen = {0}; /* number -> how often */
    long long meals = 0;
    for (int i = 0; i < n; i++) {
        for (int power = 1; power <= 1 << 21; power *= 2) meals += map_get(&seen, power - deliciousness[i], 0);
        ++*map_at(&seen, deliciousness[i]);
    }
    map_free(&seen);
    return (int)(meals % 1000000007);
}
