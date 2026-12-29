#include "pairs_divisible_by60.h"

int num_pairs_divisible_by60(const int *time, int n) {
    int count[60] = {0}, pairs = 0; /* earlier songs per remainder */
    for (int i = 0; i < n; i++) {
        int rest = time[i] % 60;
        pairs += count[(60 - rest) % 60];
        count[rest]++;
    }
    return pairs;
}
