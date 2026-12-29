#include "rank_transform.h"

#include "hash_map.h"

void array_rank_transform(const int *arr, int n, int *out) {
    for (int i = 0; i < n; i++) {
        HashMap smaller = {0};
        for (int j = 0; j < n; j++) {
            if (arr[j] < arr[i]) map_add(&smaller, arr[j]);
        }
        out[i] = smaller.size + 1;
        map_free(&smaller);
    }
}
