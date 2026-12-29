#include "furthest_building.h"

#include "heap.h"

int furthest_building(const int *heights, int n, int bricks, int ladders) {
    Heap on_ladders = {0};
    int at = 0;
    for (; at + 1 < n; at++) {
        int climb = heights[at + 1] - heights[at];
        if (climb <= 0) continue;
        heap_push(&on_ladders, climb, 0, 0);
        if (on_ladders.len > ladders) bricks -= (int)heap_pop(&on_ladders).key;
        if (bricks < 0) break;
    }
    heap_free(&on_ladders);
    return at;
}
