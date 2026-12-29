#include "largest_rectangle_histogram.h"

#include "util.h"
#include "vec.h"

int largest_rectangle_area(const int *heights, int n) {
    Vec stack = {0}; /* indices of bars, heights never falling */
    int best = 0;
    for (int i = 0; i <= n; i++) {
        int h = i == n ? 0 : heights[i];
        while (stack.len > 0 && heights[vec_top(&stack)] > h) {
            int height = heights[vec_pop(&stack)];
            int left = stack.len == 0 ? -1 : vec_top(&stack);
            best = imax(best, height * (i - left - 1));
        }
        vec_push(&stack, i);
    }
    vec_free(&stack);
    return best;
}
