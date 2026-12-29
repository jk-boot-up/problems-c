#include "hamster_food_buckets.h"

#include <string.h>

int minimum_buckets(const char *hamsters) {
    int buckets = 0, n = (int)strlen(hamsters);
    for (int i = 0; i < n; i++) {
        if (hamsters[i] == '.') continue;
        if (hamsters[i + 1] == '.') i += 2; /* also feeds a hamster at i + 2 */
        else if (i == 0 || hamsters[i - 1] == 'H') return -1;
        buckets++;
    }
    return buckets;
}
