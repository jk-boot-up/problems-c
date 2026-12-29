#include "longest_common_prefix_of_numbers.h"

#include "hash_map.h"
#include "util.h"

int longest_common_prefix(const int *arr1, int m, const int *arr2, int n) {
    HashMap prefixes = {0};
    for (int i = 0; i < m; i++) {
        for (int x = arr1[i]; x > 0; x /= 10) map_add(&prefixes, x);
    }
    int longest = 0, digits = 0;
    for (int i = 0; i < n; i++) {
        int y = arr2[i];
        while (y > longest && !map_has(&prefixes, y)) y /= 10;
        longest = imax(longest, y);
    }
    for (; longest > 0; longest /= 10) digits++;
    map_free(&prefixes);
    return digits;
}
