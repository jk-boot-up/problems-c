#include "jump_game_six.h"

#include "heap.h"

int max_result(const int *nums, int n, int k) {
    Heap best = {0}; /* scores with their index, the largest on top */
    long long score = nums[0];
    heap_push(&best, -score, 0, 0);
    for (int i = 1; i < n; i++) {
        while (heap_top(&best).value < i - k) heap_pop(&best); /* too far away */
        score = nums[i] - heap_top(&best).key;
        heap_push(&best, -score, 0, i);
    }
    heap_free(&best);
    return (int)score;
}
