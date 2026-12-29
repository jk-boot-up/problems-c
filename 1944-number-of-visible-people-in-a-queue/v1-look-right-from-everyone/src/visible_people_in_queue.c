#include "visible_people_in_queue.h"

void can_see_persons_count(const int *heights, int n, int *out) {
    for (int i = 0; i < n; i++) {
        int tallest = 0;
        out[i] = 0;
        for (int j = i + 1; j < n && tallest < heights[i]; j++) {
            if (heights[j] <= tallest) continue;
            out[i]++;
            tallest = heights[j];
        }
    }
}
