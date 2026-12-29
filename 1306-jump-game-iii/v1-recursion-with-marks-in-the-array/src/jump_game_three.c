#include "jump_game_three.h"

#include <stdbool.h>

bool can_reach(int *arr, int n, int start) {
    if (start < 0 || start >= n || arr[start] < 0) return false;
    int jump = arr[start];
    if (jump == 0) return true;
    arr[start] = -jump;
    return can_reach(arr, n, start + jump) || can_reach(arr, n, start - jump);
}
