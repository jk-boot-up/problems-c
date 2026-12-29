#include "subarray_bitwise_ors.h"

#include "hash_map.h"

int subarray_bitwise_ors(const int *arr, int n) {
    HashMap all = {0};
    for (int i = 0; i < n; i++) {
        int bits = 0;
        for (int j = i; j < n; j++) map_add(&all, bits |= arr[j]);
    }
    int count = all.size;
    map_free(&all);
    return count;
}
