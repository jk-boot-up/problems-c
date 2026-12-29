#include "covered_intervals.h"

#include <stdbool.h>

int remove_covered_intervals(int (*intervals)[2], int n) {
    int left = 0;
    for (int i = 0; i < n; i++) {
        bool covered = false;
        for (int j = 0; j < n; j++) {
            covered |= i != j && intervals[j][0] <= intervals[i][0] && intervals[i][1] <= intervals[j][1];
        }
        left += !covered;
    }
    return left;
}
