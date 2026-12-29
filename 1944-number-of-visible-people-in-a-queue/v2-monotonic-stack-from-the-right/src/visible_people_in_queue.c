#include "visible_people_in_queue.h"

#include "vec.h"

void can_see_persons_count(const int *heights, int n, int *out) {
    Vec stack = {0};
    for (int i = n - 1; i >= 0; i--) {
        out[i] = 0;
        for (; stack.len > 0 && vec_top(&stack) < heights[i]; vec_pop(&stack)) out[i]++;
        out[i] += stack.len > 0;
        vec_push(&stack, heights[i]);
    }
    vec_free(&stack);
}
