#include "pairs_divisible_by60.h"

int num_pairs_divisible_by60(const int *time, int n) {
    int pairs = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) pairs += (time[i] + time[j]) % 60 == 0;
    }
    return pairs;
}
