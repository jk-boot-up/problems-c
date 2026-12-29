#include "longest_fibonacci_subsequence.h"

#include "hash_map.h"
#include "util.h"

int len_longest_fib_subseq(const int *arr, int n) {
    HashMap values = {0};
    int best = 0;
    for (int i = 0; i < n; i++) map_add(&values, arr[i]);
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int a = arr[i], b = arr[j], length = 2;
            while (map_has(&values, (long long)a + b)) {
                b += a;
                a = b - a;
                length++;
            }
            if (length > 2) best = imax(best, length);
        }
    }
    map_free(&values);
    return best;
}
