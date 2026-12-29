#include "fruit_into_baskets.h"

#include "hash_map.h"
#include "util.h"

int total_fruit(const int *fruits, int n) {
    HashMap count = {0};
    int left = 0, best = 0;
    for (int right = 0; right < n; right++) {
        ++*map_at(&count, fruits[right]);
        while (count.size > 2) {
            int fruit = fruits[left++];
            if (--*map_at(&count, fruit) == 0) map_remove(&count, fruit);
        }
        best = imax(best, right - left + 1);
    }
    map_free(&count);
    return best;
}
