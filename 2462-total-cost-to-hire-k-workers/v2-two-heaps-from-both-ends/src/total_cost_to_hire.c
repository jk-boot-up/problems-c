#include "total_cost_to_hire.h"

#include <stdbool.h>

#include "heap.h"

long long total_cost(const int *costs, int n, int k, int candidates) {
    Heap left = {0}, right = {0};
    int lo = 0, hi = n - 1;
    long long total = 0;
    for (int session = 0; session < k; session++) {
        while (left.len < candidates && lo <= hi) heap_push(&left, costs[lo++], 0, 0);
        while (right.len < candidates && lo <= hi) heap_push(&right, costs[hi--], 0, 0);
        bool from_left = right.len == 0 || (left.len > 0 && heap_top(&left).key <= heap_top(&right).key);
        total += heap_pop(from_left ? &left : &right).key;
    }
    heap_free(&left);
    heap_free(&right);
    return total;
}
