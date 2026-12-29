#include "replace_with_greatest_on_right.h"

#include "util.h"

void replace_elements(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        int best = -1;
        for (int j = i + 1; j < n; j++) best = imax(best, arr[j]);
        arr[i] = best;
    }
}
