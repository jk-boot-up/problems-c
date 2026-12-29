#include "fruit_into_baskets.h"

#include "util.h"

int total_fruit(const int *fruits, int n) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        int a = fruits[i], b = -1, j = i;
        for (; j < n; j++) {
            if (fruits[j] == a || fruits[j] == b) continue;
            if (b != -1) break;
            b = fruits[j];
        }
        best = imax(best, j - i);
    }
    return best;
}
