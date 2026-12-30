#include "jump_game_three.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

bool can_reach(int *arr, int n, int start) {
    bool *seen = xcalloc((size_t)n, sizeof *seen), found = false;
    int *queue = xmalloc((size_t)n * sizeof *queue), tail = 0;
    queue[tail++] = start;
    seen[start] = true;
    for (int head = 0; head < tail && !found; head++) {
        int i = queue[head], both[] = {i - arr[i], i + arr[i]};
        found = arr[i] == 0;
        for (int k = 0; k < 2; k++) {
            int next = both[k];
            if (next < 0 || next >= n || seen[next]) continue;
            seen[next] = true;
            queue[tail++] = next;
        }
    }
    free(seen);
    free(queue);
    return found;
}
