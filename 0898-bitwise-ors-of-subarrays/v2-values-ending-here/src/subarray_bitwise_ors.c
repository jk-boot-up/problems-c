#include "subarray_bitwise_ors.h"

#include <stdlib.h>
#include <string.h>

#include "hash_map.h"

int subarray_bitwise_ors(const int *arr, int n) {
    HashMap all = {0};
    int ending[32], size = 0; /* the values of all parts that end here; each has more bits than the one before */
    for (int i = 0; i < n; i++) {
        int next[32], count = 0;
        next[count++] = arr[i];
        for (int k = 0; k < size; k++) {
            if ((ending[k] | arr[i]) != next[count - 1]) next[count++] = ending[k] | arr[i];
        }
        for (int k = 0; k < count; k++) map_add(&all, next[k]);
        memcpy(ending, next, sizeof next[0] * (size_t)count);
        size = count;
    }
    int count = all.size;
    map_free(&all);
    return count;
}
