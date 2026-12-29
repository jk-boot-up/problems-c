#include "ship_within_days.h"

#include "util.h"

static int days_needed(const int *weights, int n, int capacity) {
    int days = 1, load = 0;
    for (int i = 0; i < n; i++) {
        if (load + weights[i] > capacity) {
            days++;
            load = 0;
        }
        load += weights[i];
    }
    return days;
}

int ship_within_days(const int *weights, int n, int days) {
    int capacity = 0;
    for (int i = 0; i < n; i++) capacity = imax(capacity, weights[i]);
    while (days_needed(weights, n, capacity) > days) capacity++;
    return capacity;
}
