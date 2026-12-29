#include "longest_substring.h"

#include "hash_map.h"
#include "util.h"

int length_of_longest_substring(const char *s) {
    HashMap window = {0}; /* used as a set */
    int left = 0, best = 0;
    for (int right = 0; s[right]; right++) {
        while (map_has(&window, s[right])) {
            map_remove(&window, s[left++]);
        }
        map_add(&window, s[right]);
        best = imax(best, right - left + 1);
    }
    map_free(&window);
    return best;
}
