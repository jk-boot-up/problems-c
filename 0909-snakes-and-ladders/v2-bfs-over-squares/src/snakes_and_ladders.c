#include "snakes_and_ladders.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int snakes_and_ladders(int n, int board[n][n]) {
    int target = n * n, head = 0, tail = 0;
    int *dist = xmalloc((size_t)(target + 1) * sizeof *dist), *queue = xmalloc((size_t)target * sizeof *queue);
    for (int s = 0; s <= target; s++) dist[s] = -1;
    dist[1] = 0;
    queue[tail++] = 1;
    while (head < tail && dist[target] < 0) {
        int s = queue[head++];
        for (int next = s + 1; next <= imin(s + 6, target); next++) {
            int row = (next - 1) / n, column = (next - 1) % n; /* rows count from the bottom */
            int jump = board[n - 1 - row][row % 2 == 0 ? column : n - 1 - column];
            int dest = jump == -1 ? next : jump;
            if (dist[dest] == -1) {
                dist[dest] = dist[s] + 1;
                queue[tail++] = dest;
            }
        }
    }
    int result = dist[target];
    free(dist);
    free(queue);
    return result;
}
