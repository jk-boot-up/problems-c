#include "count_odds_in_range.h"

int count_odds(int low, int high) {
    int count = 0;
    for (int x = low | 1; x <= high; x += 2) count++;
    return count;
}
