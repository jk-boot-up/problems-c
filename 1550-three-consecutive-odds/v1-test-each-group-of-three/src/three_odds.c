#include "three_odds.h"

#include <stdbool.h>

bool three_consecutive_odds(const int *arr, int n) {
    for (int i = 2; i < n; i++) {
        if ((arr[i - 2] & arr[i - 1] & arr[i] & 1) == 1) return true;
    }
    return false;
}
