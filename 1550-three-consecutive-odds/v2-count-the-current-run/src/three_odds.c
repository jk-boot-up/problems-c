#include "three_odds.h"

#include <stdbool.h>

bool three_consecutive_odds(const int *arr, int n) {
    int run = 0;
    for (int i = 0; i < n && run < 3; i++) run = arr[i] % 2 == 1 ? run + 1 : 0;
    return run == 3;
}
